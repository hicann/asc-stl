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

#ifndef asc_stl_lib_guard_detail_sync_count_h
#define asc_stl_lib_guard_detail_sync_count_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/assert.h>
#include <asc/std/__atomic/memory_order.h>

namespace asc::detail {

// With diagnostics enabled, validate the value that the CAS will actually
// replace. A competing arrival or acquire invalidates the previous check.
template <class Counter, class T>
CANN_ASC_STL_HOST_SIMT_API T sync_decrement(Counter counter, T update, std::memory_order order) noexcept
{
#if CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED
    T current = counter.load(std::memory_order_relaxed);
    do {
        CANN_ASC_STL_DETAIL_ASSERT(update >= 0 && update <= current, "arrival exceeds remaining count");
    } while (!counter.compare_exchange_strong(current, current - update, order, std::memory_order_relaxed));
    return current;
#else
    return counter.fetch_sub(update, order);
#endif
}

template <class Counter, class T>
CANN_ASC_STL_HOST_SIMT_API void sync_release(Counter counter, T update, [[maybe_unused]] T maximum) noexcept
{
#if CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED
    T current = counter.load(std::memory_order_relaxed);
    do {
        CANN_ASC_STL_DETAIL_ASSERT(
            update >= 0 && current >= 0 && update <= maximum - current, "semaphore release outside [0, max() - count]");
    } while (!counter.compare_exchange_strong(
        current, current + update, std::memory_order_release, std::memory_order_relaxed));
#else
    (void)counter.fetch_add(update, std::memory_order_release);
#endif
}

}  // namespace asc::detail

#endif  // asc_stl_lib_guard_detail_sync_count_h
