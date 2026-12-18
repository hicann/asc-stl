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

#ifndef asc_stl_lib_experimental_latch_latch_h
#define asc_stl_lib_experimental_latch_latch_h

#include <asc/__detail/precondition.h>
#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/config.h"
#include <asc/atomic>
#include <asc/std/cstddef>
#include <asc/std/cstdint>

#if asc_stl_lib_experimental_pure_simt
#include <asc/std/__atomic/backend.h>
#include <asc/std/__atomic/memory_order.h>
#include <simt_api/device_atomic_functions.h>
#include <simt_api/device_sync_functions.h>
#endif

namespace asc {

template <memory_scope Scope>
class latch {
    static_assert(Scope == memory_scope::block || Scope == memory_scope::device, "invalid latch scope");
    using count_type = asc::std::uint32_t;
    mutable count_type remaining_;

public:
    latch() = delete;
    latch(const latch&) = delete;
    latch& operator=(const latch&) = delete;
    ~latch() noexcept = default;

    asc_stl_lib_experimental_host_device static constexpr asc::std::ptrdiff_t max() noexcept
    {
        return 2147483647;
    }

#if asc_stl_lib_experimental_pure_simt
    __aicore__ explicit latch(asc::std::ptrdiff_t expected) noexcept : remaining_(static_cast<count_type>(expected))
    {
        CANN_ASC_STL_DETAIL_PRECONDITION(0 <= expected && expected <= max(), "invalid latch initial count");
    }

    __aicore__ void count_down(asc::std::ptrdiff_t update = 1) noexcept
    {
        CANN_ASC_STL_DETAIL_PRECONDITION(0 <= update && update <= max(), "invalid latch update");
        const auto amount = static_cast<count_type>(update);
        if constexpr (Scope == memory_scope::block) {
            order_block_memory();
        } else {
            detail::atomic_fence_before(asc::std::memory_order_release);
        }
        auto remaining = load_count();
        for (;;) {
            CANN_ASC_STL_DETAIL_PRECONDITION(amount <= remaining, "latch update exceeds remaining count");
            const auto observed = asc_atomic_cas(&remaining_, remaining, remaining - amount);
            if (observed == remaining) {
                return;
            }
            remaining = observed;
        }
    }

    __aicore__ bool try_wait() const noexcept
    {
        if (load_count() != 0) {
            return false;
        }
        if constexpr (Scope == memory_scope::block) {
            order_block_memory();
        } else {
            // A waiter may have cached the GM payload before other blocks published it.
            detail::atomic_fence_after(asc::std::memory_order_acquire, &remaining_);
        }
        return true;
    }

    __aicore__ void wait() const noexcept
    {
        detail::spin_backoff backoff;
        while (!try_wait()) {
            if (!backoff.poll()) {
                backoff.backoff();
            }
        }
    }

    __aicore__ void arrive_and_wait(asc::std::ptrdiff_t update = 1) noexcept
    {
        count_down(update);
        wait();
    }

private:
    __aicore__ count_type load_count() const noexcept
    {
        return asc_atomic_cas(&remaining_, count_type{0}, count_type{0});
    }

    __aicore__ static void order_block_memory() noexcept
    {
        // Publish payload writes before a decrement, or acquire them after observing zero.
        detail::atomic_compiler_barrier();
        // BiSheng 9.2.2 can fail to lower the inlined block fence between
        // compiler barriers. The device fence also orders accesses within a block.
        asc_threadfence();
        detail::atomic_compiler_barrier();
    }
#else
    explicit latch(asc::std::ptrdiff_t) = delete;
#endif
};

}  // namespace asc

#endif  // asc_stl_lib_experimental_latch_latch_h
