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

#ifndef asc_stl_lib_experimental_mdspan_views_h
#define asc_stl_lib_experimental_mdspan_views_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "accessors.h"
#if __has_include(<asc/__memory/storage_ref.h>)
#include <asc/__memory/storage_ref.h>
#else
#include <asc/__memory/views.h>
#endif

namespace asc {

namespace detail {

template <template <class> class Wrapper, class A>
struct mdspan_guide_accessor {
    using type = A;
};
template <template <class> class Wrapper, class A>
struct mdspan_guide_accessor<Wrapper, Wrapper<A>> {
    using type = A;
};

}  // namespace detail

#define asc_stl_lib_experimental_mdspan_view(Name, Accessor)                                                       \
    template <class T, class E, class L = asc::std::layout_right, class A = asc::std::default_accessor<T>>         \
    class Name : public asc::std::mdspan<T, E, L, Accessor<A>> {                                                   \
        using Base = asc::std::mdspan<T, E, L, Accessor<A>>;                                                       \
                                                                                                                   \
    public:                                                                                                        \
        using Base::Base;                                                                                          \
        asc_stl_lib_experimental_host_device constexpr Name() noexcept(                                            \
            asc::std::is_nothrow_default_constructible_v<Base>) = default;                                         \
        friend asc_stl_lib_experimental_host_device constexpr void swap(Name& left, Name& right) noexcept          \
        {                                                                                                          \
            swap(static_cast<Base&>(left), static_cast<Base&>(right));                                             \
        }                                                                                                          \
    };                                                                                                             \
                                                                                                                   \
    template <class T, class... I,                                                                                 \
        asc::std::enable_if_t<(sizeof...(I) > 0) && (asc::std::is_convertible_v<I, asc::std::size_t> && ...), int> =\
            0>                                                                                                     \
    asc_stl_lib_experimental_host_device explicit Name(                                                            \
        T*, I...) -> Name<T,                                                                                       \
                      asc::std::extents<asc::std::size_t, asc::std::__mdspan_detail::__maybe_static_ext<I>...>>;   \
                                                                                                                   \
    template <class P, asc::std::enable_if_t<asc::std::is_pointer_v<detail::bare_type<P>>, int> = 0>               \
    asc_stl_lib_experimental_host_device Name(                                                                     \
        P&&) -> Name<asc::std::remove_pointer_t<detail::bare_type<P>>, asc::std::extents<asc::std::size_t>>;       \
                                                                                                                   \
    template <class T, asc::std::size_t N>                                                                         \
    asc_stl_lib_experimental_host_device Name(                                                                     \
        T(&)[N]) -> Name<T, asc::std::extents<asc::std::size_t, N>>;                                               \
                                                                                                                   \
    template <class T, class I, asc::std::size_t N>                                                                \
    asc_stl_lib_experimental_host_device Name(T*, const asc::std::array<I, N>&)                                    \
        -> Name<T, asc::std::dextents<asc::std::size_t, N>>;                                                       \
                                                                                                                   \
    template <class T, class I, asc::std::size_t N>                                                                \
    asc_stl_lib_experimental_host_device Name(T*, asc::std::span<I, N>)                                            \
        -> Name<T, asc::std::dextents<asc::std::size_t, N>>;                                                       \
                                                                                                                   \
    template <class T, class I, asc::std::size_t... E>                                                             \
    asc_stl_lib_experimental_host_device Name(T*, const asc::std::extents<I, E...>&)                               \
        -> Name<T, asc::std::extents<I, E...>>;                                                                    \
                                                                                                                   \
    template <class T, class M>                                                                                    \
    asc_stl_lib_experimental_host_device Name(T*, const M&)                                                        \
        -> Name<T, typename M::extents_type, typename M::layout_type>;                                             \
                                                                                                                   \
    template <class H, class M, class A>                                                                           \
    asc_stl_lib_experimental_host_device Name(                                                                     \
        H, const M&, const A&) -> Name<typename A::element_type, typename M::extents_type, typename M::layout_type,\
                                   typename detail::mdspan_guide_accessor<Accessor, A>::type>

asc_stl_lib_experimental_mdspan_view(host_mdspan, host_accessor);
asc_stl_lib_experimental_mdspan_view(restrict_mdspan, restrict_accessor);

#undef asc_stl_lib_experimental_mdspan_view

template <class T>
inline constexpr bool is_host_accessible_v = false;
template <class T>
inline constexpr bool is_device_accessible_v = false;

template <template <class> class Wrapper, class A>
inline constexpr bool is_host_accessible_v<Wrapper<A>> = is_host_accessible_v<A>;
template <template <class> class Wrapper, class A>
inline constexpr bool is_device_accessible_v<Wrapper<A>> = is_device_accessible_v<A>;
template <class A>
inline constexpr bool is_host_accessible_v<host_accessor<A>> = true;
template <class A>
inline constexpr bool is_device_accessible_v<device_accessor<A>> = true;
template <class T, class E, class L, class A>
inline constexpr bool is_host_accessible_v<asc::std::mdspan<T, E, L, A>> = is_host_accessible_v<A>;
template <class T, class E, class L, class A>
inline constexpr bool is_device_accessible_v<asc::std::mdspan<T, E, L, A>> = is_device_accessible_v<A>;

template <class T>
inline constexpr bool is_restrict_mdspan_v = false;
template <class T, class E, class L, class A>
inline constexpr bool is_restrict_mdspan_v<asc::std::mdspan<T, E, L, A>> = is_restrict_accessor_v<A>;

template <class T>
struct memory_space_of;

template <class A>
struct memory_space_of<host_accessor<A>> : asc::std::integral_constant<memory_space, memory_space::host> {};
template <class A>
struct memory_space_of<device_accessor<A>> : asc::std::integral_constant<memory_space, memory_space::global> {};
template <class A>
struct memory_space_of<restrict_accessor<A>> : memory_space_of<A> {};

template <class T, class E, class L, class A>
struct memory_space_of<host_mdspan<T, E, L, A>> : memory_space_of<host_accessor<A>> {};
template <class T, class E, class L, class A>
struct memory_space_of<restrict_mdspan<T, E, L, A>> : memory_space_of<A> {};

// Standard slicing returns the base view with the offset accessor.
template <class T, class E, class L, class A>
struct memory_space_of<asc::std::mdspan<T, E, L, A>> : memory_space_of<A> {};

}  // namespace asc

#endif  // asc_stl_lib_experimental_mdspan_views_h
