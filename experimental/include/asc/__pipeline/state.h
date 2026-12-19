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

#ifndef asc_stl_lib_experimental_pipeline_state_h
#define asc_stl_lib_experimental_pipeline_state_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/atomic>
#include <asc/std/cstdint>
#include "../__detail/config.h"

#if asc_stl_lib_experimental_pure_simt
#include <asc/std/__atomic/backend.h>
#include <asc/std/__type_traits/is_same.h>
#include <simt_api/cooperative_groups.h>
#include <simt_api/device_atomic_functions.h>
#include <simt_api/device_sync_functions.h>
#endif

namespace asc {

using thread_scope = memory_scope;
inline constexpr thread_scope thread_scope_block = memory_scope::block;
#if __has_include("../__atomic/scope_support.h")
inline constexpr thread_scope thread_scope_thread = memory_scope::thread;
#else
// The pre-experimental <asc/atomic> names only block (0) and device (1).
inline constexpr thread_scope thread_scope_thread = static_cast<thread_scope>(2);
#endif

template <thread_scope Scope>
class pipeline;

template <thread_scope Scope, asc::std::uint8_t Stages>
class pipeline_shared_state;

namespace detail {

// The host may reserve GM using sizeof(pipeline_shared_state<...>).
struct pipeline_slot {
    unsigned produced;
    unsigned released;
};

#if asc_stl_lib_experimental_pure_simt

// Both totals are cumulative. A slot advances by exactly one block per
// generation. No producer can lap a consumer, even when the totals wrap.
struct pipeline_cursor {
    unsigned index = 0;
    unsigned previous = 0;

    __aicore__ void advance(unsigned capacity, unsigned participants) noexcept
    {
        if (++index == capacity) {
            index = 0;
            previous += participants;
        }
    }
};

__aicore__ inline void pipeline_fence() noexcept
{
    atomic_compiler_barrier();
    asc_threadfence();
    atomic_compiler_barrier();
}

__aicore__ inline bool pipeline_ready(unsigned* counter, unsigned expected) noexcept
{
    return asc_atomic_add(counter, 0u) == expected;
}

// Coalesce arrivals for a common counter. Divergent lanes may be operating
// on different pipelines. Each must publish its own accesses before voting.
__aicore__ inline void pipeline_arrive(unsigned* counter) noexcept
{
    pipeline_fence();
    const auto group = cooperative_groups::coalesced_threads();
    const auto address = reinterpret_cast<asc::std::uintptr_t>(counter);
    const auto first = group.shfl(address, 0);
    if (group.all(address == first)) {
        if (group.thread_rank() == 0) {
            (void)asc_atomic_add(counter, static_cast<unsigned>(group.size()));
        }
    } else {
        (void)asc_atomic_add(counter, 1u);
    }
}

__aicore__ inline void pipeline_wait(unsigned* counter, unsigned expected) noexcept
{
    const auto group = cooperative_groups::coalesced_threads();
    const auto address = reinterpret_cast<asc::std::uintptr_t>(counter);
    const auto first = group.shfl(address, 0);
    const auto target = group.shfl(expected, 0);
    if (!group.all(address == first && target == expected) || group.thread_rank() == 0) {
        spin_backoff backoff;
        while (!pipeline_ready(counter, expected)) {
            if (!backoff.poll()) {
                backoff.backoff();
            }
        }
    }
    pipeline_fence();
}

#endif

}  // namespace detail

#if asc_stl_lib_experimental_pure_simt

template <class Group, thread_scope Scope, asc::std::uint8_t Stages>
__aicore__ pipeline<Scope> make_pipeline(const Group& group, pipeline_shared_state<Scope, Stages>* state);

__aicore__ inline pipeline<thread_scope_thread> make_pipeline();

#endif

template <thread_scope Scope, asc::std::uint8_t Stages>
class pipeline_shared_state {
    static_assert(Scope == thread_scope_block, "pipeline shared state requires block scope");
    static_assert(Stages > 0, "pipeline requires at least one stage");

    unsigned owners_;
    detail::pipeline_slot slots_[Stages];

public:
    pipeline_shared_state(const pipeline_shared_state&) = delete;
    pipeline_shared_state(pipeline_shared_state&&) = delete;
    pipeline_shared_state& operator=(const pipeline_shared_state&) = delete;
    pipeline_shared_state& operator=(pipeline_shared_state&&) = delete;
#if asc_stl_lib_experimental_pure_simt
    __aicore__ pipeline_shared_state() noexcept = default;
    __aicore__ ~pipeline_shared_state() noexcept = default;

private:
    template <class G, thread_scope S, asc::std::uint8_t N>
    friend __aicore__ pipeline<S> make_pipeline(const G&, pipeline_shared_state<S, N>*);

#else
    pipeline_shared_state() = delete;
#endif
};

}  // namespace asc

#endif  // asc_stl_lib_experimental_pipeline_state_h
