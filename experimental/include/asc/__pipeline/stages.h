/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef asc_stl_lib_experimental_pipeline_stages_h
#define asc_stl_lib_experimental_pipeline_stages_h

#include <asc/__detail/precondition.h>
#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if defined(ASC_STL_EXPERIMENTAL_SIMT_CLOCK_HZ)
#error "Use asc_stl_lib_experimental_simt_clock_hz instead"
#endif

#include <asc/barrier>
#include <asc/std/__chrono/time_point.h>
#include "state.h"
#if asc_stl_lib_experimental_pure_simt && defined(asc_stl_lib_experimental_simt_clock_hz)
#include <asc/__semaphore/timeout.h>
#include <utils/debug/asc_time.h>
#endif

namespace asc {

#if asc_stl_lib_experimental_pure_simt

namespace detail {

template <thread_scope Scope>
__aicore__ bool pipeline_active(const pipeline<Scope>& pipe) noexcept
{
    if constexpr (Scope == thread_scope_block) {
        return pipe.owners_ != nullptr;
    }
    return true;
}

}  // namespace detail

template <thread_scope Scope>
class pipeline {
    static_assert(Scope == thread_scope_block, "unsupported pipeline scope");

    unsigned* owners_;
    detail::pipeline_slot* slots_;
    unsigned capacity_;
    unsigned participants_;
    detail::pipeline_cursor head_;
    detail::pipeline_cursor tail_;

    template <class G, thread_scope S, asc::std::uint8_t N>
    friend __aicore__ pipeline<S> make_pipeline(const G&, pipeline_shared_state<S, N>*);
    friend __aicore__ bool detail::pipeline_active<Scope>(const pipeline&) noexcept;

    __aicore__ pipeline(unsigned* owners, detail::pipeline_slot* slots, unsigned capacity, unsigned participants)
        : owners_(owners), slots_(slots), capacity_(capacity), participants_(participants)
    {}

    __aicore__ bool try_wait() const noexcept
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        if (!detail::pipeline_ready(&slots_[tail_.index].produced, tail_.previous + participants_)) {
            return false;
        }
        detail::pipeline_fence();
        return true;
    }

public:
    pipeline(const pipeline&) = delete;
    pipeline& operator=(const pipeline&) = delete;
    pipeline& operator=(pipeline&&) = delete;

    __aicore__ pipeline(pipeline&& other) noexcept
        : owners_(other.owners_),
          slots_(other.slots_),
          capacity_(other.capacity_),
          participants_(other.participants_),
          head_(other.head_),
          tail_(other.tail_)
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        other.owners_ = nullptr;
    }

    __aicore__ ~pipeline() noexcept
    {
        if (owners_ != nullptr) {
            (void)quit();
        }
    }

    __aicore__ bool quit()
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        auto* owners = owners_;
        owners_ = nullptr;
        detail::pipeline_fence();
        // Owners count handles independently of the per-slot arrivals.
        return asc_atomic_add(owners, ~0u) == 1u;
    }

    __aicore__ void producer_acquire()
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        detail::pipeline_wait(&slots_[head_.index].released, head_.previous);
    }

    __aicore__ void producer_commit()
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        detail::pipeline_arrive(&slots_[head_.index].produced);
        head_.advance(capacity_, participants_);
    }

    __aicore__ void consumer_wait()
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        detail::pipeline_wait(&slots_[tail_.index].produced, tail_.previous + participants_);
    }

    __aicore__ void consumer_release()
    {
        asc_stl_lib_detail_precondition(owners_ != nullptr, "pipeline handle is no longer active");
        detail::pipeline_arrive(&slots_[tail_.index].released);
        tail_.advance(capacity_, participants_);
    }

#if defined(asc_stl_lib_experimental_simt_clock_hz)
    template <class Rep, class Period>
    [[nodiscard]] __aicore__ bool consumer_wait_for(const asc::std::chrono::duration<Rep, Period>& rel_time)
    {
        const auto start = clock();
        if (try_wait()) {
            return true;
        }
        const auto ticks = detail::semaphore_ticks<asc_stl_lib_experimental_simt_clock_hz>(rel_time);
        while (clock() - start < ticks) {
            if (try_wait()) {
                return true;
            }
        }
        return false;
    }
#else
    template <class Rep, class Period>
    __aicore__ bool consumer_wait_for(const asc::std::chrono::duration<Rep, Period>&) = delete;
#endif

    template <class Clock, class Duration>
    [[nodiscard]] __aicore__ bool consumer_wait_until(const asc::std::chrono::time_point<Clock, Duration>& abs_time)
    {
        do {
            if (try_wait()) {
                return true;
            }
        } while (Clock::now() < abs_time);
        return false;
    }
};

template <class Group, thread_scope Scope, asc::std::uint8_t Stages>
__aicore__ pipeline<Scope> make_pipeline(const Group& group, pipeline_shared_state<Scope, Stages>* state)
{
    static_assert(asc::std::is_same_v<Group, cooperative_groups::thread_block>, "pipeline requires a complete block");
    const unsigned participants = group.size();
    asc_stl_lib_detail_precondition(state != nullptr, "make_pipeline requires shared state");
    if (group.thread_rank() == 0) {
        state->owners_ = participants;
        for (unsigned i = 0; i < Stages; ++i) {
            state->slots_[i] = {0, 0};
        }
    }
    group.sync();
    return pipeline<Scope>(&state->owners_, state->slots_, Stages, participants);
}

// A thread owns its storage. There is no other consumer to wait for, and
// every operation completes synchronously before the next batch starts.
template <>
class pipeline<thread_scope_thread> {
    friend __aicore__ pipeline<thread_scope_thread> make_pipeline();
    __aicore__ pipeline() = default;

public:
    __aicore__ pipeline(pipeline&&) noexcept = default;
    pipeline(const pipeline&) = delete;
    pipeline& operator=(const pipeline&) = delete;
    pipeline& operator=(pipeline&&) = delete;
    __aicore__ ~pipeline() noexcept = default;

    __aicore__ void producer_acquire()
    {}
    __aicore__ void producer_commit()
    {
        detail::atomic_compiler_barrier();
    }
    __aicore__ void consumer_wait()
    {
        detail::atomic_compiler_barrier();
    }
    __aicore__ void consumer_release()
    {}

    template <class Rep, class Period>
    [[nodiscard]] __aicore__ bool consumer_wait_for(const asc::std::chrono::duration<Rep, Period>&)
    {
        consumer_wait();
        return true;
    }

    template <class Clock, class Duration>
    [[nodiscard]] __aicore__ bool consumer_wait_until(const asc::std::chrono::time_point<Clock, Duration>&)
    {
        consumer_wait();
        return true;
    }

    __aicore__ bool quit()
    {
        return true;
    }
};

__aicore__ inline pipeline<thread_scope_thread> make_pipeline()
{
    return pipeline<thread_scope_thread>();
}

template <asc::std::uint8_t Prior>
__aicore__ void pipeline_consumer_wait_prior(pipeline<thread_scope_thread>& pipe)
{
    // Even the newest Prior batches have already completed on this backend.
    pipe.consumer_wait();
}

template <thread_scope Scope>
__aicore__ void pipeline_producer_commit(pipeline<thread_scope_thread>& pipe, barrier<Scope>&)
{
    static_assert(Scope == thread_scope_block, "pipeline requires a block barrier");
    // No transfer is outstanding. The caller still owes its normal arrival.
    pipe.producer_commit();
}

#endif  // asc_stl_lib_experimental_pure_simt

}  // namespace asc

#endif  // asc_stl_lib_experimental_pipeline_stages_h
