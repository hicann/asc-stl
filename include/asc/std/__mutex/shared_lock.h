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

#ifndef asc_stl_lib_guard_std_detail_mutex_shared_lock_h
#define asc_stl_lib_guard_std_detail_mutex_shared_lock_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__memory/addressof.h>
#include <asc/std/__mutex/lock_tags.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class Mutex>
class shared_lock {
public:
    using mutex_type = Mutex;

    CANN_ASC_STL_API shared_lock() noexcept = default;
    CANN_ASC_STL_API explicit shared_lock(mutex_type& mutex) : mutex_(::asc::std::addressof(mutex)), owns_(true)
    {
        mutex_->lock_shared();
    }
    CANN_ASC_STL_API shared_lock(mutex_type& mutex, defer_lock_t) noexcept : mutex_(::asc::std::addressof(mutex))
    {}
    CANN_ASC_STL_API shared_lock(mutex_type& mutex, try_to_lock_t)
        : mutex_(::asc::std::addressof(mutex)), owns_(mutex.try_lock_shared())
    {}
    CANN_ASC_STL_API shared_lock(mutex_type& mutex, adopt_lock_t) noexcept
        : mutex_(::asc::std::addressof(mutex)), owns_(true)
    {}
    shared_lock(const shared_lock&) = delete;
    shared_lock& operator=(const shared_lock&) = delete;
    CANN_ASC_STL_API shared_lock(shared_lock&& other) noexcept : mutex_(other.mutex_), owns_(other.owns_)
    {
        other.mutex_ = nullptr;
        other.owns_ = false;
    }
    CANN_ASC_STL_API shared_lock& operator=(shared_lock&& other) noexcept
    {
        if (owns_)
            mutex_->unlock_shared();
        mutex_ = other.mutex_;
        owns_ = other.owns_;
        other.mutex_ = nullptr;
        other.owns_ = false;
        return *this;
    }
    CANN_ASC_STL_API ~shared_lock()
    {
        if (owns_)
            mutex_->unlock_shared();
    }
    CANN_ASC_STL_API void lock()
    {
        mutex_->lock_shared();
        owns_ = true;
    }
    CANN_ASC_STL_API bool try_lock()
    {
        owns_ = mutex_->try_lock_shared();
        return owns_;
    }
    CANN_ASC_STL_API void unlock()
    {
        mutex_->unlock_shared();
        owns_ = false;
    }
    CANN_ASC_STL_API void swap(shared_lock& other) noexcept  // NOLINT(build/include_what_you_use)
    {
        mutex_type* mutex = mutex_;
        const bool owns = owns_;
        mutex_ = other.mutex_;
        owns_ = other.owns_;
        other.mutex_ = mutex;
        other.owns_ = owns;
    }
    CANN_ASC_STL_API mutex_type* release() noexcept
    {
        mutex_type* value = mutex_;
        mutex_ = nullptr;
        owns_ = false;
        return value;
    }
    CANN_ASC_STL_API mutex_type* mutex() const noexcept
    {
        return mutex_;
    }
    CANN_ASC_STL_API bool owns_lock() const noexcept
    {
        return owns_;
    }
    CANN_ASC_STL_API explicit operator bool() const noexcept
    {
        return owns_;
    }

private:
    mutex_type* mutex_ = nullptr;
    bool owns_ = false;
};

template <class Mutex>
CANN_ASC_STL_API void swap(
    shared_lock<Mutex>& left, shared_lock<Mutex>& right) noexcept  // NOLINT(build/include_what_you_use)
{
    left.swap(right);
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_mutex_shared_lock_h
