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

#ifndef asc_stl_lib_experimental_mdspan_layout_geometry_h
#define asc_stl_lib_experimental_mdspan_layout_geometry_h

#include <asc/__detail/precondition.h>
#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/checked_size.h"
#include "../__detail/integer_range.h"
#include <asc/std/array>

namespace asc {

namespace detail {

asc_stl_lib_experimental_host_device inline void invalid_layout() noexcept
{
    CANN_ASC_STL_DETAIL_SHARED_PRECONDITION(false, "invalid layout dimension, stride or offset");
    __builtin_unreachable();
}

template <class Extents>
asc_stl_lib_experimental_host_device constexpr bool empty_extents(const Extents& extents) noexcept
{
    for (typename Extents::rank_type dim = 0; dim < Extents::rank(); ++dim) {
        if (extents.extent(dim) == 0) {
            return true;
        }
    }
    return false;
}

// The standard dense mappings multiply extents in order, even for an empty shape.
template <class Index, asc::std::size_t Rank>
asc_stl_lib_experimental_host_device constexpr bool extent_product(
    const asc::std::array<Index, Rank>& extents, asc::std::make_unsigned_t<Index>& count) noexcept
{
    using Size = asc::std::make_unsigned_t<Index>;
    count = 1;
    for (Index extent : extents) {
        if (!checked_multiply(count, static_cast<Size>(extent), count) || !representable<Index>(count)) {
            return false;
        }
    }
    return true;
}

template <class Extents>
struct affine_bounds {
    using Index = typename Extents::index_type;
    using Limit = asc::std::make_unsigned_t<Index>;

    Limit down = 0;
    Limit up = 0;

    template <class Stride>
    asc_stl_lib_experimental_host_device constexpr bool measure(
        const Extents& extents, const asc::std::array<Stride, Extents::rank()>& strides) noexcept
    {
        if (empty_extents(extents)) {
            return true;
        }
        const auto max = static_cast<Limit>((asc::std::numeric_limits<Index>::max)());
        for (typename Extents::rank_type i = 0; i < Extents::rank(); ++i) {
            const auto extent = extents.extent(i);
            if (extent < 0) {
                return false;
            }
            if (extent == 1) {
                continue;
            }
            const auto step = magnitude(strides[i]);
            Limit delta = 0;
            auto& total = strides[i] < 0 ? down : up;
            if (!representable<Limit>(step) ||
                !checked_multiply(static_cast<Limit>(extent - 1), static_cast<Limit>(step), delta) ||
                delta > max - total) {
                return false;
            }
            total += delta;
        }
        return true;
    }
};

// Match the standard layout_stride constructor's ordering requirement before
// constructing a mapping from untrusted layout values.
template <class Extents>
asc_stl_lib_experimental_host_device constexpr bool valid_positive_strides(
    const Extents& extents, const asc::std::array<typename Extents::index_type, Extents::rank()>& strides) noexcept
{
    using Limit = typename Extents::size_type;
    using Rank = typename Extents::rank_type;
    asc::std::array<Rank, Extents::rank()> order{};
    for (Rank i = 0; i < Extents::rank(); ++i) {
        if (strides[i] <= 0) {
            return false;
        }
        Rank j = i;
        while (j != 0 &&
            (strides[i] < strides[order[j - 1]] ||
                (strides[i] == strides[order[j - 1]] && extents.extent(i) < extents.extent(order[j - 1])))) {
            order[j] = order[j - 1];
            --j;
        }
        order[j] = i;
    }
    for (Rank i = 1; i < Extents::rank(); ++i) {
        const Rank axis = order[i - 1];
        Limit covered = 0;
        if (!checked_multiply(static_cast<Limit>(strides[axis]), static_cast<Limit>(extents.extent(axis)), covered) ||
            covered > static_cast<Limit>(strides[order[i]])) {
            return false;
        }
    }
    return true;
}

}  // namespace detail

}  // namespace asc

#endif  // asc_stl_lib_experimental_mdspan_layout_geometry_h
