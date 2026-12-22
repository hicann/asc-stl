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

#ifndef asc_stl_lib_guard_std_detail_mutex_lock_guard_h
#define asc_stl_lib_guard_std_detail_mutex_lock_guard_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__mutex/lock_tags.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class Mutex>
class lock_guard {
public:
    using mutex_type = Mutex;

    CANN_ASC_STL_API explicit lock_guard(mutex_type& mutex) : mutex_(mutex)
    {
        mutex_.lock();
    }
    CANN_ASC_STL_API lock_guard(mutex_type& mutex, adopt_lock_t) noexcept : mutex_(mutex)
    {}
    CANN_ASC_STL_API ~lock_guard()
    {
        mutex_.unlock();
    }
    lock_guard(const lock_guard&) = delete;
    lock_guard& operator=(const lock_guard&) = delete;

private:
    mutex_type& mutex_;
};

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_mutex_lock_guard_h
