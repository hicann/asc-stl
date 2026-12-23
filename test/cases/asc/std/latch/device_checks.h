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

#ifndef asc_stl_lib_guard_test_cases_asc_std_latch_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_latch_device_checks_h

#include <asc/std/latch>
#include <asc/std/new>

namespace asc_stl_test_latch {
CANN_ASC_STL_HOST_SIMT_API int check(int seed, void* workspace)
{
    using gate = asc::std::latch;
    static_assert(gate::max() >= 7);
    auto* countdown = static_cast<gate*>(workspace);
    ::new (static_cast<void*>(countdown)) gate(seed);
    if (countdown->try_wait())
        return 1;
    countdown->count_down(0);
    countdown->count_down(5);
    if (countdown->try_wait())
        return 2;
    countdown->count_down();
    countdown->arrive_and_wait();
    countdown->wait();
    if (!countdown->try_wait())
        return 3;
    countdown->~gate();
    auto* open = static_cast<gate*>(workspace);
    ::new (static_cast<void*>(open)) gate(0);
    open->wait();
    open->arrive_and_wait(0);
    const bool ready = open->try_wait();
    open->~gate();
    if (!ready)
        return 4;
    auto* largest = ::new (workspace) gate(gate::max());
    if (largest->try_wait())
        return 5;
    largest->count_down(gate::max() - 1);
    if (largest->try_wait())
        return 6;
    largest->arrive_and_wait(1);
    const gate& finished = *largest;
    finished.wait();
    finished.wait();
    const bool past = finished.try_wait();
    largest->~gate();
    return past ? 0 : 7;
}
}  // namespace asc_stl_test_latch

#endif  // asc_stl_lib_guard_test_cases_asc_std_latch_device_checks_h
