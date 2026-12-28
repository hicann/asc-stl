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

#ifndef asc_stl_lib_guard_test_support_standard_lock_semantics_h
#define asc_stl_lib_guard_test_support_standard_lock_semantics_h

#include <asc/std/mutex>
#include <asc/std/shared_mutex>
#include <asc/std/utility>

namespace asc_stl_standard_lock_test {

namespace ast = asc::std;

struct lock_state {
    int holders = 0;

    asc_stl_lib_api void lock()
    {
        holders = -1;
    }

    asc_stl_lib_api bool try_lock()
    {
        if (holders != 0)
            return false;
        lock();
        return true;
    }

    asc_stl_lib_api void unlock()
    {
        holders = 0;
    }

    asc_stl_lib_api void lock_shared()
    {
        ++holders;
    }

    asc_stl_lib_api bool try_lock_shared()
    {
        if (holders < 0)
            return false;
        lock_shared();
        return true;
    }

    asc_stl_lib_api void unlock_shared()
    {
        --holders;
    }
};

template <class LeftType, class RightType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int evaluate_shared_ownership(LeftType& left, RightType& right)
{
    ast::shared_lock<lock_state> shared(left, ast::defer_lock);
    ast::shared_lock<lock_state> other(right, ast::defer_lock);
    left.lock();
    if (shared.try_lock())
        return 5;
    left.unlock();
    shared.lock();
    if (!shared || left.holders != 1 || shared.mutex() != &left)
        return 6;
    shared.swap(other);
    shared = ast::move(other);
    if (!shared || other.mutex() != nullptr || shared.release() != &left || shared.mutex() != nullptr ||
        left.holders != 1)
        return 7;
    left.unlock_shared();
    return 0;
}

asc_stl_lib_api int evaluate_locks()
{
    lock_state left, right;
    right.lock();
    if (ast::try_lock(left, right) != 1 || left.holders != 0 || right.holders != -1)
        return 1;
    right.unlock();
    if (ast::try_lock(left, right) != -1 || left.holders != -1 || right.holders != -1)
        return 2;
    left.unlock();
    right.unlock();

    ast::unique_lock<lock_state> one(left, ast::defer_lock);
    ast::unique_lock<lock_state> two(right, ast::defer_lock);
    one.lock();
    ast::swap(one, two);
    if (two.mutex() != &left || !two.owns_lock() || one.owns_lock())
        return 3;
    one = ast::move(two);
    if (!one || two.mutex() != nullptr || one.release() != &left || one.mutex() != nullptr || left.holders != -1)
        return 4;
    left.unlock();

    return evaluate_shared_ownership(left, right);
}

}  // namespace asc_stl_standard_lock_test

#endif  // asc_stl_lib_guard_test_support_standard_lock_semantics_h
