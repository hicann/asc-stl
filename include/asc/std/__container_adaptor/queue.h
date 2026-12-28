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

#ifndef asc_stl_lib_guard_std_detail_container_adaptor_queue_h
#define asc_stl_lib_guard_std_detail_container_adaptor_queue_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/assert.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__utility/declval.h>

asc_stl_lib_begin_namespace

template <class T, class Container>
class queue {
    static_assert(is_same_v<T, typename Container::value_type>, "queue requires T to match Container::value_type");

public:
    using container_type = Container;
    using value_type = typename Container::value_type;
    using size_type = typename Container::size_type;
    using reference = typename Container::reference;
    using const_reference = typename Container::const_reference;

    asc_stl_lib_api constexpr queue() = default;
    asc_stl_lib_api constexpr explicit queue(const Container& container) : c(container)
    {}
    asc_stl_lib_api constexpr explicit queue(Container&& container) : c(static_cast<Container&&>(container))
    {}
    asc_stl_lib_api constexpr bool empty() const
    {
        return c.empty();
    }
    asc_stl_lib_api constexpr size_type size() const
    {
        return c.size();
    }
    asc_stl_lib_api constexpr reference front()
    {
        asc_stl_lib_detail_assert(!empty(), "queue::front: empty container");
        return c.front();
    }
    asc_stl_lib_api constexpr const_reference front() const
    {
        asc_stl_lib_detail_assert(!empty(), "queue::front: empty container");
        return c.front();
    }
    asc_stl_lib_api constexpr reference back()
    {
        asc_stl_lib_detail_assert(!empty(), "queue::back: empty container");
        return c.back();
    }
    asc_stl_lib_api constexpr const_reference back() const
    {
        asc_stl_lib_detail_assert(!empty(), "queue::back: empty container");
        return c.back();
    }
    asc_stl_lib_api constexpr void push(const value_type& value)
    {
        c.push_back(value);
    }
    asc_stl_lib_api constexpr void push(value_type&& value)
    {
        c.push_back(static_cast<value_type&&>(value));
    }
    template <class... Args>
    asc_stl_lib_api constexpr decltype(auto) emplace(Args&&... args)
    {
        return c.emplace_back(static_cast<Args&&>(args)...);
    }
    asc_stl_lib_api constexpr void pop()
    {
        asc_stl_lib_detail_assert(!empty(), "queue::pop: empty container");
        c.pop_front();
    }
    asc_stl_lib_api constexpr void swap(queue& other) noexcept(  // NOLINT(build/include_what_you_use)
        noexcept(::asc::std::declval<Container&>().swap(::asc::std::declval<Container&>())))
    {
        c.swap(other.c);
    }

protected:
    Container c{};
};

template <class T, class Container>
asc_stl_lib_api constexpr void swap(  // NOLINT(build/include_what_you_use)
    queue<T, Container>& left,
    queue<T, Container>& right) noexcept(noexcept(left.swap(right)))  // NOLINT(build/include_what_you_use)
{
    left.swap(right);
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_container_adaptor_queue_h
