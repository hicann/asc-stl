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

#ifndef asc_stl_lib_guard_std_detail_set_set_h
#define asc_stl_lib_guard_std_detail_set_set_h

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

template <class Key, class Compare, class Allocator>
class set {
    using tree_type = __arena_associative_detail::basic_tree<Key, Key, __arena_associative_detail::identity_key<Key>,
        Compare, Allocator>;

public:
    using value_type = Key;
    using size_type = __SIZE_TYPE__;
    using iterator = typename tree_type::iterator;
    asc_stl_lib_api explicit set(const Allocator& allocator) : tree_(Compare{}, allocator)
    {}
    asc_stl_lib_api set(const Compare& compare, const Allocator& allocator) : tree_(compare, allocator)
    {}
    set(const set&) = delete;
    set& operator=(const set&) = delete;
    asc_stl_lib_api set(set&&) noexcept = default;
    asc_stl_lib_api set& operator=(set&&) noexcept = default;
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
    asc_stl_lib_api pair<iterator, bool> insert(const Key& key)
    {
        __arena_pair<iterator, bool> result = tree_.insert(key);
        return pair<iterator, bool>(result.first, result.second);  // NOLINT(build/include_what_you_use)
    }
    asc_stl_lib_api pair<iterator, bool> insert(Key&& key)
    {
        __arena_pair<iterator, bool> result = tree_.insert(static_cast<Key&&>(key));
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
    asc_stl_lib_api void clear() noexcept
    {
        tree_.clear();
    }

private:
    tree_type tree_;
};

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_set_set_h
