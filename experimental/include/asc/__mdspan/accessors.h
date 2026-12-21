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

#ifndef asc_stl_lib_experimental_mdspan_accessors_h
#define asc_stl_lib_experimental_mdspan_accessors_h

#include <asc/__detail/precondition.h>
#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/mdspan>
#include "../__detail/checked_size.h"
#include "../__detail/address_space.h"
#include "../__detail/config.h"

namespace asc {

template <class A>
class host_accessor;
template <class A>
class device_accessor;
template <class A>
class restrict_accessor;

template <class T>
inline constexpr bool is_host_accessor_v = false;
template <class A>
inline constexpr bool is_host_accessor_v<host_accessor<A>> = true;
template <class T>
inline constexpr bool is_device_accessor_v = false;
template <class A>
inline constexpr bool is_device_accessor_v<device_accessor<A>> = true;
template <class T>
inline constexpr bool is_managed_accessor_v = false;
template <class T>
inline constexpr bool is_host_device_managed_accessor_v =
    is_host_accessor_v<T> || is_device_accessor_v<T> || is_managed_accessor_v<T>;
template <class T>
inline constexpr bool is_restrict_accessor_v = false;
template <class A>
inline constexpr bool is_restrict_accessor_v<restrict_accessor<A>> = true;

namespace detail {

template <class A, template <class> class Wrapper>
class mdspan_accessor_state : public A {
public:
    using element_type = typename A::element_type;
    using offset_policy = Wrapper<typename A::offset_policy>;

    asc_stl_lib_experimental_host_device constexpr mdspan_accessor_state() noexcept(
        asc::std::is_nothrow_default_constructible_v<A>) = default;

    template <class B = A, asc::std::enable_if_t<asc::std::is_constructible_v<B, const B&>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr mdspan_accessor_state(const A& accessor) noexcept(
        asc::std::is_nothrow_constructible_v<A, const A&>)
        : A(accessor)
    {}

    template <class B = A, asc::std::enable_if_t<asc::std::is_constructible_v<B, B&&>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr mdspan_accessor_state(A&& accessor) noexcept(
        asc::std::is_nothrow_constructible_v<A, A&&>)
        : A(asc::std::move(accessor))
    {}

    template <class B, asc::std::enable_if_t<asc::std::is_convertible_v<const B&, A>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr mdspan_accessor_state(const Wrapper<B>& source) noexcept(
        asc::std::is_nothrow_constructible_v<A, const B&>)
        : A(static_cast<const B&>(source))
    {}

    template <class B,
        asc::std::enable_if_t<asc::std::is_constructible_v<A, const B&> && !asc::std::is_convertible_v<const B&, A>,
            int> = 0>
    asc_stl_lib_experimental_host_device explicit constexpr mdspan_accessor_state(const Wrapper<B>& source) noexcept(
        asc::std::is_nothrow_constructible_v<A, const B&>)
        : A(static_cast<const B&>(source))
    {}

    template <class B, asc::std::enable_if_t<asc::std::is_convertible_v<B&&, A>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr mdspan_accessor_state(Wrapper<B>&& source) noexcept(
        asc::std::is_nothrow_constructible_v<A, B&&>)
        : A(static_cast<B&&>(source))
    {}

    template <class B,
        asc::std::enable_if_t<asc::std::is_constructible_v<A, B&&> && !asc::std::is_convertible_v<B&&, A>, int> = 0>
    asc_stl_lib_experimental_host_device explicit constexpr mdspan_accessor_state(Wrapper<B>&& source) noexcept(
        asc::std::is_nothrow_constructible_v<A, B&&>)
        : A(static_cast<B&&>(source))
    {}
};

template <class A,
    bool Rebind = asc::std::is_same_v<A, asc::std::default_accessor<typename A::element_type>> &&
        address_kind_v<typename A::data_handle_type> == address_kind::unknown>
struct mdspan_device_access {
    using data_handle_type = typename A::data_handle_type;
    using reference = typename A::reference;

#if asc_stl_lib_experimental_simd && defined(__NPU_DEVICE__)
    static_assert(!asc::std::is_pointer_v<data_handle_type> ||
            address_kind_v<data_handle_type> == address_kind::gm,
        "the underlying pointer must point to GM");
#endif

    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE static constexpr reference access(
        const A& accessor, data_handle_type pointer, asc::std::size_t n) noexcept(noexcept(accessor.access(pointer, n)))
    {
        return accessor.access(pointer, n);
    }

    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE static constexpr data_handle_type offset(
        const A& accessor, data_handle_type pointer, asc::std::size_t n) noexcept(noexcept(accessor.offset(pointer, n)))
    {
        return accessor.offset(pointer, n);
    }
};

template <class A>
struct mdspan_device_access<A, true> {
    using Element = typename A::element_type;
#if asc_stl_lib_experimental_simd && defined(__NPU_DEVICE__)
    using data_handle_type = __gm__ Element*;
#else
    using data_handle_type = typename A::data_handle_type;
#endif
    using reference = decltype(*asc::std::declval<data_handle_type>());

    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE static constexpr reference access(
        const A&, data_handle_type pointer, asc::std::size_t n) noexcept
    {
        return pointer[n];
    }

    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE static constexpr data_handle_type offset(
        const A&, data_handle_type pointer, asc::std::size_t n) noexcept
    {
        if (n == 0) {
            return pointer;
        }
#if defined(__NPU_DEVICE__)
        return pointer + n;
#else
        // A Host GM handle does not denote a Host C++ array.
        asc::std::uintptr_t bytes = 0;
        asc::std::uintptr_t address = reinterpret_cast<asc::std::uintptr_t>(pointer);
        if (!pointer || !checked_multiply<asc::std::uintptr_t>(n, sizeof(Element), bytes) ||
            !checked_add(address, bytes, address)) {
            CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(false, "GM offset cannot be represented");
            __builtin_unreachable();
        }
        return reinterpret_cast<data_handle_type>(address);
#endif
    }
};

}  // namespace detail

// Keep the base private so converting a view cannot discard its device access policy.
template <class A>
class device_accessor : private detail::mdspan_accessor_state<A, device_accessor> {
    template <class, template <class> class>
    friend class detail::mdspan_accessor_state;

    using State = detail::mdspan_accessor_state<A, device_accessor>;
    using Access = detail::mdspan_device_access<A>;
    static_assert(!is_host_device_managed_accessor_v<A>, "an address space accessor already supplies a memory domain");

public:
    using State::State;
    using typename State::element_type;
    using typename State::offset_policy;
    using data_handle_type = typename Access::data_handle_type;
    using reference = typename Access::reference;

    // BiSheng's Host pass also defines the ASC language mode macros.
#if defined(__NPU_DEVICE__)
    // Inline through the access policy so a mixed SIMT VF emits its own native load or store.
    CANN_ASC_STL_DEVICE_API CANN_ASC_STL_DETAIL_FORCE_INLINE constexpr reference access(data_handle_type pointer,
        asc::std::size_t n) const noexcept(noexcept(Access::access(static_cast<const A&>(*this), pointer, n)))
    {
        return Access::access(static_cast<const A&>(*this), pointer, n);
    }
#else
    reference access(data_handle_type, asc::std::size_t) const = delete;
#endif

    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE constexpr data_handle_type offset(data_handle_type pointer,
        asc::std::size_t n) const noexcept(noexcept(Access::offset(static_cast<const A&>(*this), pointer, n)))
    {
        return Access::offset(static_cast<const A&>(*this), pointer, n);
    }
};

template <class A>
class host_accessor : public detail::mdspan_accessor_state<A, host_accessor> {
    using State = detail::mdspan_accessor_state<A, host_accessor>;
    static_assert(!is_host_device_managed_accessor_v<A>, "an address space accessor already supplies a memory domain");

public:
    using State::State;
    using data_handle_type = typename A::data_handle_type;
    using reference = typename A::reference;

#if !asc_stl_lib_experimental_pure_simt
    asc_stl_lib_experimental_host constexpr reference access(data_handle_type pointer, asc::std::size_t n) const
        noexcept(noexcept(asc::std::declval<const A&>().access(pointer, n)))
    {
        return A::access(pointer, n);
    }
#else
    reference access(data_handle_type, asc::std::size_t) const = delete;
#endif

    asc_stl_lib_experimental_host_device constexpr data_handle_type offset(data_handle_type pointer,
        asc::std::size_t n) const noexcept(noexcept(asc::std::declval<const A&>().offset(pointer, n)))
    {
        return A::offset(pointer, n);
    }
};

template <class A>
class restrict_accessor : public detail::mdspan_accessor_state<A, restrict_accessor> {
    using State = detail::mdspan_accessor_state<A, restrict_accessor>;
    using Pointer = typename A::data_handle_type;
    static_assert(asc::std::is_pointer_v<Pointer>, "restrict_accessor requires a pointer-based accessor");

public:
    using State::State;
    using data_handle_type = Pointer __restrict;
    using reference = typename A::reference;

    template <class B = A,
        class = decltype(asc::std::declval<const B&>().access(asc::std::declval<Pointer>(), asc::std::size_t{}))>
    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE constexpr reference access(data_handle_type pointer,
        asc::std::size_t n) const noexcept(noexcept(asc::std::declval<const B&>().access(pointer, n)))
    {
        return A::access(pointer, n);
    }

    template <class B = A,
        class = decltype(asc::std::declval<const B&>().offset(asc::std::declval<Pointer>(), asc::std::size_t{}))>
    CANN_ASC_STL_API CANN_ASC_STL_DETAIL_FORCE_INLINE constexpr Pointer offset(data_handle_type pointer,
        asc::std::size_t n) const noexcept(noexcept(asc::std::declval<const B&>().offset(pointer, n)))
    {
        return A::offset(pointer, n);
    }
};

}  // namespace asc

#endif  // asc_stl_lib_experimental_mdspan_accessors_h
