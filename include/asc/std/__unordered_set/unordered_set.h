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

#ifndef asc_stl_lib_guard_std_detail_unordered_set_unordered_set_h
#define asc_stl_lib_guard_std_detail_unordered_set_unordered_set_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__hash_table/hash_table.h>

namespace asc::std {

template <class Key, class Hash, class Equal, class Allocator>
class unordered_set {
    using table_type = __arena_associative_detail::basic_hash_table<Key, Key,
        __arena_associative_detail::identity_key<Key>, Hash, Equal, Allocator>;

public:
    using size_type = __SIZE_TYPE__;
    using iterator = typename table_type::iterator;
    asc_stl_lib_api explicit unordered_set(const Allocator& allocator) : table_(Hash{}, Equal{}, allocator)
    {}
    unordered_set(const unordered_set&) = delete;
    unordered_set& operator=(const unordered_set&) = delete;
    asc_stl_lib_api unordered_set(unordered_set&&) noexcept = default;
    asc_stl_lib_api unordered_set& operator=(unordered_set&&) noexcept = default;
    asc_stl_lib_api bool empty() const noexcept
    {
        return table_.empty();
    }
    asc_stl_lib_api size_type size() const noexcept
    {
        return table_.size();
    }
    asc_stl_lib_api size_type bucket_count() const noexcept
    {
        return table_.bucket_count();
    }
    asc_stl_lib_api iterator begin() noexcept
    {
        return table_.begin();
    }
    asc_stl_lib_api iterator end() noexcept
    {
        return table_.end();
    }
    asc_stl_lib_api __arena_pair<iterator, bool> insert(const Key& key)
    {
        return table_.insert(key);
    }
    asc_stl_lib_api __arena_pair<iterator, bool> insert(Key&& key)
    {
        return table_.insert(static_cast<Key&&>(key));
    }
    asc_stl_lib_api iterator find(const Key& key) noexcept
    {
        return table_.find(key);
    }
    asc_stl_lib_api size_type count(const Key& key) noexcept
    {
        return table_.count(key);
    }
    asc_stl_lib_api void clear() noexcept
    {
        table_.clear();
    }

private:
    table_type table_;
};

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_unordered_set_unordered_set_h
