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

#ifndef asc_stl_lib_experimental_utility_static_for_h
#define asc_stl_lib_experimental_utility_static_for_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "../__detail/integer.h"
#include <asc/std/cstddef>
#include <asc/std/limits>
#include <asc/std/utility>

namespace asc {

namespace detail {

template <auto Start, decltype(Start) End, decltype(Start) Step>
CANN_ASC_STL_HOST_DEVICE constexpr asc::std::size_t unroll_count() noexcept
{
    using T = decltype(Start);
    using U = asc::std::make_unsigned_t<T>;
    static_assert(Step != 0, "static_for requires a nonzero step");
    if constexpr ((Step > 0 && Start < End) || (Step < 0 && Start > End)) {
        constexpr U distance = Step > 0 ? static_cast<U>(U(End) - U(Start)) : static_cast<U>(U(Start) - U(End));
        constexpr U step = Step > 0 ? U(Step) : static_cast<U>(U(0) - U(Step));
        constexpr U count = distance / step + (distance % step != 0);
        static_assert(count <= asc::std::numeric_limits<asc::std::size_t>::max(), "static_for range is too large");
        return static_cast<asc::std::size_t>(count);
    }
    return 0;
}

template <auto Start, decltype(Start) Step, asc::std::size_t Position>
CANN_ASC_STL_HOST_DEVICE constexpr auto unroll_index() noexcept
{
    using T = decltype(Start);
    using U = asc::std::make_unsigned_t<T>;
    const auto raw =
        static_cast<U>(static_cast<unsigned long long>(U(Start)) + static_cast<unsigned long long>(U(Step)) * Position);
    if constexpr (asc::std::is_signed_v<T>) {
        if (raw > static_cast<U>(asc::std::numeric_limits<T>::max())) {
            return static_cast<T>(-1 - static_cast<T>(asc::std::numeric_limits<U>::max() - raw));
        }
    }
    return static_cast<T>(raw);
}

template <auto Start, decltype(Start) Step, asc::std::size_t... I, class F, class... Args>
CANN_ASC_STL_HOST_DEVICE constexpr void unroll(asc::std::index_sequence<I...>, F& operation, Args&&... args) noexcept(
    (noexcept(operation(asc::std::integral_constant<decltype(Start), unroll_index<Start, Step, I>()>{},
         static_cast<Args&&>(args)...)) &&
        ...))
{
    (static_cast<void>(operation(
         asc::std::integral_constant<decltype(Start), unroll_index<Start, Step, I>()>{}, static_cast<Args&&>(args)...)),
        ...);
}

template <auto Start, decltype(Start) End, decltype(Start) Step>
using unroll_positions = asc::std::make_index_sequence<unroll_count<Start, End, Step>()>;

}  // namespace detail

template <auto Start, decltype(Start) End, decltype(Start) Step = decltype(Start){1}, class Operator, class... Args,
    asc::std::enable_if_t<detail::standard_integer<decltype(Start)>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr void static_for(Operator&& operation, Args&&... args) noexcept(noexcept(
    detail::unroll<Start, Step>(detail::unroll_positions<Start, End, Step>{}, operation, static_cast<Args&&>(args)...)))
{
    detail::unroll<Start, Step>(detail::unroll_positions<Start, End, Step>{}, operation, static_cast<Args&&>(args)...);
}

template <auto N, class Operator, class... Args, asc::std::enable_if_t<detail::standard_integer<decltype(N)>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr void static_for(Operator&& operation, Args&&... args) noexcept(
    noexcept(static_for<decltype(N){0}, N>(static_cast<Operator&&>(operation), static_cast<Args&&>(args)...)))
{
    static_for<decltype(N){0}, N>(static_cast<Operator&&>(operation), static_cast<Args&&>(args)...);
}

template <class Index, Index Start, Index End, Index Step = Index{1}, class Operator, class... Args,
    asc::std::enable_if_t<detail::standard_integer<Index>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr void static_for(Operator&& operation, Args&&... args) noexcept(
    noexcept(static_for<Start, End, Step>(static_cast<Operator&&>(operation), static_cast<Args&&>(args)...)))
{
    static_for<Start, End, Step>(static_cast<Operator&&>(operation), static_cast<Args&&>(args)...);
}

template <class Index, Index N, class Operator, class... Args,
    asc::std::enable_if_t<detail::standard_integer<Index>, int> = 0>
CANN_ASC_STL_HOST_DEVICE constexpr void static_for(Operator&& operation, Args&&... args) noexcept(
    noexcept(static_for<N>(static_cast<Operator&&>(operation), static_cast<Args&&>(args)...)))
{
    static_for<N>(static_cast<Operator&&>(operation), static_cast<Args&&>(args)...);
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_utility_static_for_h
