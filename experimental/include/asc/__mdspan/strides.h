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

#ifndef asc_stl_lib_experimental_mdspan_strides_h
#define asc_stl_lib_experimental_mdspan_strides_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "layout_geometry.h"
#include "../__detail/integer.h"
#include <asc/std/cstdint>
#include <asc/std/mdspan>

namespace asc {

inline constexpr asc::std::ptrdiff_t dynamic_stride = PTRDIFF_MIN;

template <class Offset, asc::std::ptrdiff_t... S>
class strides
    : private asc::std::__mdspan_detail::__maybe_static_array<Offset, asc::std::ptrdiff_t, dynamic_stride, S...> {
    using Storage = asc::std::__mdspan_detail::__maybe_static_array<Offset, asc::std::ptrdiff_t, dynamic_stride, S...>;
    static_assert(detail::standard_integer<Offset> && asc::std::is_signed_v<Offset>, "strides requires signed offsets");
    static_assert(((S == dynamic_stride || detail::representable<Offset>(S)) && ...),
        "a fixed stride must be representable as offset_type");

public:
    using offset_type = Offset;
    using size_type = asc::std::make_unsigned_t<Offset>;
    using rank_type = asc::std::size_t;

    asc_stl_lib_experimental_host_device static constexpr rank_type rank() noexcept
    {
        return sizeof...(S);
    }

    asc_stl_lib_experimental_host_device static constexpr rank_type rank_dynamic() noexcept
    {
        return asc::std::__mdspan_detail::__count_dynamic_v<asc::std::ptrdiff_t, dynamic_stride, S...>;
    }

private:
    template <class I>
    static constexpr bool valid_value_type =
        asc::std::is_convertible_v<const I&, Offset> && asc::std::is_nothrow_constructible_v<Offset, const I&>;

    template <class I>
    asc_stl_lib_experimental_host_device static constexpr Offset checked_value(const I& value) noexcept
    {
        using Value = decltype(asc::std::__de_ice(value));
        if constexpr (detail::standard_integer<Value>) {
            if (!detail::representable<Offset>(asc::std::__de_ice(value))) {
                detail::invalid_layout();
            }
        }
        return static_cast<Offset>(value);
    }

    template <class I, rank_type N>
    asc_stl_lib_experimental_host_device static constexpr Storage make_storage(asc::std::span<I, N> values) noexcept
    {
        asc::std::array<Offset, N> converted{};
        for (rank_type i = 0; i < N; ++i) {
            converted[i] = checked_value(values[i]);
            if constexpr (N != rank_dynamic()) {
                const auto fixed = Storage::__static_value(i);
                if (fixed != dynamic_stride && converted[i] != fixed) {
                    detail::invalid_layout();
                }
            }
        }
        return Storage(asc::std::span<const Offset, N>(converted.data(), N));
    }

    template <asc::std::ptrdiff_t... R>
    asc_stl_lib_experimental_host_device static constexpr bool compatible() noexcept
    {
        if constexpr (sizeof...(R) != rank()) {
            return false;
        } else {
            return ((S == dynamic_stride || R == dynamic_stride || S == R) && ...);
        }
    }

    template <asc::std::ptrdiff_t... R>
    asc_stl_lib_experimental_host_device static constexpr bool explicit_conversion() noexcept
    {
        if constexpr (sizeof...(R) != rank()) {
            return false;
        } else {
            return ((S != dynamic_stride && R == dynamic_stride) || ...);
        }
    }

    template <class Other>
    asc_stl_lib_experimental_host_device static constexpr auto all_values(const Other& source) noexcept
    {
        asc::std::array<typename Other::offset_type, rank()> result{};
        for (rank_type i = 0; i < rank(); ++i) {
            result[i] = source.stride(i);
        }
        return result;
    }

public:
    asc_stl_lib_experimental_host_device constexpr strides() noexcept = default;

    template <class... I,
        asc::std::enable_if_t<
            (sizeof...(I) == rank() || sizeof...(I) == rank_dynamic()) && (valid_value_type<I> && ...), int> = 0>
    asc_stl_lib_experimental_host_device explicit constexpr strides(I... values) noexcept
        : strides(asc::std::array<Offset, sizeof...(I)>{checked_value(values)...})
    {}

    template <class I, rank_type N, asc::std::enable_if_t<N == rank_dynamic() && valid_value_type<I>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr strides(const asc::std::array<I, N>& values) noexcept
        : strides(asc::std::span<const I, N>(values.data(), N))
    {}

    template <class I, rank_type N,
        asc::std::enable_if_t<N == rank() && N != rank_dynamic() && valid_value_type<I>, int> = 0>
    asc_stl_lib_experimental_host_device explicit constexpr strides(const asc::std::array<I, N>& values) noexcept
        : strides(asc::std::span<const I, N>(values.data(), N))
    {}

    template <class I, rank_type N, asc::std::enable_if_t<N == rank_dynamic() && valid_value_type<I>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr strides(asc::std::span<I, N> values) noexcept
        : Storage(make_storage(values))
    {}

    template <class I, rank_type N,
        asc::std::enable_if_t<N == rank() && N != rank_dynamic() && valid_value_type<I>, int> = 0>
    asc_stl_lib_experimental_host_device explicit constexpr strides(asc::std::span<I, N> values) noexcept
        : Storage(make_storage(values))
    {}

    template <class Other, asc::std::ptrdiff_t... R,
        asc::std::enable_if_t<compatible<R...>() && !explicit_conversion<R...>(), int> = 0>
    asc_stl_lib_experimental_host_device constexpr strides(const asc::strides<Other, R...>& source) noexcept
        : strides(all_values(source))
    {}

    template <class Other, asc::std::ptrdiff_t... R,
        asc::std::enable_if_t<compatible<R...>() && explicit_conversion<R...>(), int> = 0>
    asc_stl_lib_experimental_host_device explicit constexpr strides(const asc::strides<Other, R...>& source) noexcept
        : strides(all_values(source))
    {}

    asc_stl_lib_experimental_host_device static constexpr asc::std::ptrdiff_t static_stride(rank_type dim) noexcept
    {
        if (dim >= rank()) {
            detail::invalid_layout();
        }
        return Storage::__static_value(dim);
    }

    asc_stl_lib_experimental_host_device constexpr Offset stride(rank_type dim) const noexcept
    {
        if (dim >= rank()) {
            detail::invalid_layout();
        }
        return Storage::__value(dim);
    }

    template <class Other, asc::std::ptrdiff_t... R>
    asc_stl_lib_experimental_host_device friend constexpr bool operator==(
        const strides& left, const asc::strides<Other, R...>& right) noexcept
    {
        if constexpr (sizeof...(R) != rank()) {
            return false;
        }
        for (rank_type i = 0; i < rank(); ++i) {
            if (left.stride(i) != right.stride(i)) {
                return false;
            }
        }
        return true;
    }

#if CANN_ASC_STL_DETAIL_STD_VER <= 2017
    template <class Other, asc::std::ptrdiff_t... R>
    asc_stl_lib_experimental_host_device friend constexpr bool operator!=(
        const strides& left, const asc::strides<Other, R...>& right) noexcept
    {
        return !(left == right);
    }
#endif
};

namespace detail {

template <class Offset, asc::std::size_t... I>
asc_stl_lib_experimental_host_device auto dynamic_strides_type(
    asc::std::index_sequence<I...>) -> asc::strides<Offset, (static_cast<void>(I), dynamic_stride)...>;

template <class T>
inline constexpr bool is_mdspan_strides_v = false;
template <class Offset, asc::std::ptrdiff_t... S>
inline constexpr bool is_mdspan_strides_v<asc::strides<Offset, S...>> = true;

}  // namespace detail

template <class Offset, asc::std::size_t Rank>
using dstrides = decltype(detail::dynamic_strides_type<Offset>(asc::std::make_index_sequence<Rank>{}));

template <asc::std::size_t Rank, class Offset = asc::std::ptrdiff_t>
using steps = dstrides<Offset, Rank>;

}  // namespace asc

#endif  // asc_stl_lib_experimental_mdspan_strides_h
