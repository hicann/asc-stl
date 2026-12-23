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

#ifndef asc_stl_lib_guard_std_detail_utility_arena_pair_h
#define asc_stl_lib_guard_std_detail_utility_arena_pair_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

namespace asc::std {

template <class First, class Second>
struct __arena_pair {
    First first;
    Second second;

    CANN_ASC_STL_API __arena_pair() = default;
    CANN_ASC_STL_API explicit __arena_pair(const First& key) : first(key), second()
    {}
    template <class Left, class Right>
    CANN_ASC_STL_API __arena_pair(Left&& left, Right&& right)
        : first(static_cast<Left&&>(left)), second(static_cast<Right&&>(right))
    {}
};

namespace __arena_associative_detail {

template <class Key>
struct identity_key {
    CANN_ASC_STL_API const Key& operator()(const Key& value) const noexcept
    {
        return value;
    }
};

template <class Key, class Mapped>
struct __arena_pair_key : identity_key<Key> {
    // operator[] passes only the key so the mapped value is constructed on a miss.
    using identity_key<Key>::operator();

    CANN_ASC_STL_API const Key& operator()(const __arena_pair<const Key, Mapped>& value) const noexcept
    {
        return value.first;
    }
};
}  // namespace __arena_associative_detail

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_utility_arena_pair_h
