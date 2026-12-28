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

#ifndef asc_stl_lib_guard_test_support_lock_address_checks_h
#define asc_stl_lib_guard_test_support_lock_address_checks_h

#include <asc/std/__memory/addressof.h>
#include <asc/std/mutex>

namespace asc_stl_lock_test {

template <class Counter>
struct custom_address : Counter {
    asc_stl_lib_api custom_address* operator&() noexcept  // NOLINT(runtime/operator)
    {
        return nullptr;
    }
};

template <template <class> class Lock, class Counter>
asc_stl_lib_api int check_address()
{
    custom_address<Counter> target;
    {
        Lock<custom_address<Counter>> guard(target, asc::std::try_to_lock);
        if (!guard.owns_lock() || guard.mutex() != asc::std::addressof(target) || !target.held)
            return 91;
    }
    return target.held || target.releases != 1 ? 92 : 0;
}

template <class Lock, class Counter>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_transfer(Counter& a, Counter& b, Lock& empty, Lock& deferred)
{
    Lock attempted(a, asc::std::try_to_lock);
    if (attempted || attempted.mutex() != &a || !attempted.try_lock())
        return 2;
    attempted.unlock();
    if (attempted.owns_lock() || attempted.mutex() != &a || a.held || a.releases != 1)
        return 8;
    attempted.lock();
    deferred.lock();
    deferred = static_cast<Lock&&>(attempted);
    if (b.held || b.releases != 1 || !a.held || !deferred || attempted.mutex() != nullptr)
        return 3;
    Lock moved(static_cast<Lock&&>(deferred));
    asc::std::swap(empty, moved);  // NOLINT(build/include_what_you_use)
    if (moved.owns_lock() || empty.release() != &a || !a.held || empty.mutex() != nullptr)
        return 4;
    Lock adopted(a, asc::std::adopt_lock);
    Lock direct(b);
    direct.swap(adopted);
    return direct.mutex() == &a && adopted.mutex() == &b ? 0 : 5;
}

}  // namespace asc_stl_lock_test

#endif  // asc_stl_lib_guard_test_support_lock_address_checks_h
