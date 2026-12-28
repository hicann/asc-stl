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

#ifndef asc_stl_lib_guard_std_detail_map_map_h
#define asc_stl_lib_guard_std_detail_map_map_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__tree/tree.h>
#include <asc/std/__utility/pair.h>

namespace asc::std {

// Members use asc_stl_lib_api like the set/unordered_* family: under the
// CCE SIMD branch asc_stl_lib_host_simt_api would degrade these to host-only
// calls, diverging from the sibling associative containers.
template <class Key, class T, class Compare, class Allocator>
class map {
public:
    using value_type = __arena_pair<const Key, T>;

private:
    using tree_type = __arena_associative_detail::basic_tree<Key, value_type,
        __arena_associative_detail::__arena_pair_key<Key, T>, Compare, Allocator>;

public:
    using size_type = __SIZE_TYPE__;
    using iterator = typename tree_type::iterator;
    asc_stl_lib_api explicit map(const Allocator& allocator) : tree_(Compare{}, allocator)
    {}
    asc_stl_lib_api map(const Compare& compare, const Allocator& allocator) : tree_(compare, allocator)
    {}
    map(const map&) = delete;
    map& operator=(const map&) = delete;
    asc_stl_lib_api map(map&&) noexcept = default;
    asc_stl_lib_api map& operator=(map&&) noexcept = default;
    asc_stl_lib_api bool empty() const noexcept
    {
        return tree_.empty();
    }
    asc_stl_lib_api size_type size() const noexcept
    {
        return tree_.size();
    }
    asc_stl_lib_api iterator begin() noexcept
    {
        return tree_.begin();
    }
    asc_stl_lib_api iterator end() noexcept
    {
        return tree_.end();
    }
    asc_stl_lib_api pair<iterator, bool> insert(const value_type& value)
    {
        __arena_pair<iterator, bool> result = tree_.insert(value);
        return pair<iterator, bool>(result.first, result.second);  // NOLINT(build/include_what_you_use)
    }
    asc_stl_lib_api pair<iterator, bool> insert(value_type&& value)
    {
        __arena_pair<iterator, bool> result = tree_.insert(static_cast<value_type&&>(value));
        return pair<iterator, bool>(result.first, result.second);  // NOLINT(build/include_what_you_use)
    }
    asc_stl_lib_api iterator find(const Key& key) noexcept
    {
        return tree_.find(key);
    }
    asc_stl_lib_api size_type count(const Key& key) noexcept
    {
        return tree_.count(key);
    }
    asc_stl_lib_api T& operator[](const Key& key)
    {
        return tree_.insert(key).first->second;
    }
    asc_stl_lib_api void clear() noexcept
    {
        tree_.clear();
    }

private:
    tree_type tree_;
};

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_map_map_h
