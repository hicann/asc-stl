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

#ifndef asc_stl_lib_guard_test_cases_asc_std_mutex_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_mutex_device_checks_h

#include <asc/std/mutex>
#include <asc/std/type_traits>
#include <asc/std/utility>
#include "../../../../support/lock_address_checks.h"

namespace asc_stl_test_mutex {
struct counter {
    bool held = false;
    int failures = 0;
    int releases = 0;
    CANN_ASC_STL_API void lock() noexcept
    {
        held = true;
    }
    CANN_ASC_STL_API bool try_lock() noexcept
    {
        if (failures > 0) {
            --failures;
            return false;
        }
        if (held)
            return false;
        held = true;
        return true;
    }
    CANN_ASC_STL_API void unlock() noexcept
    {
        held = false;
        ++releases;
    }
};

CANN_ASC_STL_API int check(int seed = 7)
{
    using lock = asc::std::unique_lock<counter>;
    if (const int status = asc_stl_lock_test::check_address<asc::std::unique_lock, counter>())
        return status;
    namespace s = asc::std;
    static_assert(
        s::is_same_v<decltype(s::adopt_lock), const s::adopt_lock_t> && !s::is_constructible_v<s::adopt_lock_t, int>);
    static_assert(s::is_same_v<decltype(s::defer_lock), const s::defer_lock_t> &&
        !s::is_same_v<s::defer_lock_t, s::adopt_lock_t>);
    static_assert(s::is_same_v<decltype(s::try_to_lock), const s::try_to_lock_t> &&
        !s::is_same_v<s::try_to_lock_t, s::defer_lock_t>);
    static_assert(
        s::is_same_v<lock::mutex_type, counter> && s::is_same_v<decltype(s::declval<lock&>().mutex()), counter*>);
    counter a, b;
    a.failures = 1;
    lock empty;
    if (empty.release() != nullptr)
        return 14;
    lock associated(b, asc::std::defer_lock);
    if (associated.release() != &b || associated.mutex() != nullptr || associated.owns_lock() || b.held || b.releases)
        return 15;
    lock deferred(b, asc::std::defer_lock);
    if (empty.owns_lock() || empty.mutex() != nullptr || deferred || deferred.mutex() != &b)
        return 1;
    {
        lock attempted(a, asc::std::try_to_lock);
        if (attempted || attempted.mutex() != &a || !attempted.try_lock())
            return 2;
        attempted.unlock();
        attempted.lock();
        deferred.lock();
        deferred = static_cast<lock&&>(attempted);
        if (b.held || b.releases != 1 || !a.held || !deferred || attempted.mutex() != nullptr)
            return 3;
        lock moved(static_cast<lock&&>(deferred));
        asc::std::swap(empty, moved);  // NOLINT(build/include_what_you_use)
        if (moved.owns_lock() || empty.release() != &a || !a.held || empty.mutex() != nullptr)
            return 4;
        lock adopted(a, asc::std::adopt_lock);
        lock direct(b);
        direct.swap(adopted);
        if (direct.mutex() != &a || adopted.mutex() != &b)
            return 5;
    }

    {
        asc::std::lock_guard<counter> guard(a);
        if (!a.held)
            return 6;
    }
    const int before_adopt = a.releases;
    a.lock();
    {
        asc::std::lock_guard<counter> adopted(a, asc::std::adopt_lock);
        if (!a.held)
            return 7;
    }
    if (a.held || a.releases != before_adopt + 1)
        return 16;
    for (int fail = 0; fail <= 4; ++fail) {
        counter group[4]{};
        if (fail < 4)
            group[fail].failures = 1;
        const int result = asc::std::try_lock(group[0], group[1], group[2], group[3]);
        if (result != (fail == 4 ? -1 : fail))
            return 8;
        for (int i = 0; i < 4; ++i) {
            if (group[i].held != (fail == 4) || group[i].releases != (i < fail && fail != 4 ? 1 : 0))
                return 9;
            if (group[i].held)
                group[i].unlock();
        }
    }
    counter group[3]{};
    group[2].failures = seed == 7 ? 1 : 2;
    {
        asc::std::scoped_lock<counter, counter, counter> guard(group[0], group[1], group[2]);
        if (!group[0].held || !group[1].held || !group[2].held || group[0].releases != (seed == 7 ? 1 : 2) ||
            group[1].releases != (seed == 7 ? 1 : 2))
            return 10;
    }
    for (auto& m : group)
        if (m.held)
            return 11;
    {
        asc::std::scoped_lock<> empty;
        asc::std::scoped_lock<> adopt_empty(asc::std::adopt_lock);
        (void)empty;
        (void)adopt_empty;
        asc::std::scoped_lock<counter> one(a);
        if (!a.held)
            return 12;
    }

    return !a.held && !b.held ? 0 : 13;
}
}  // namespace asc_stl_test_mutex

#endif  // asc_stl_lib_guard_test_cases_asc_std_mutex_device_checks_h
