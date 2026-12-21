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

#ifndef asc_stl_lib_experimental_mdspan_dlpack_import_h
#define asc_stl_lib_experimental_mdspan_dlpack_import_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "dlpack_support.h"

#if asc_stl_lib_experimental_mdspan_dlpack
namespace asc::detail {

template <class E>
auto dl_dense_steps(const E& extents, bool left, bool positive) -> asc::std::array<asc::std::int64_t, E::rank()>
{
    asc::std::array<asc::std::int64_t, E::rank()> strides{};
    asc::std::uint64_t step = 1;
    for (asc::std::size_t i = 0; i < E::rank(); ++i) {
        if (!representable<asc::std::int64_t>(step)) {
            throw ::std::invalid_argument("DLPack dense strides are not representable");
        }
        const auto dim = left ? i : E::rank() - i - 1;
        strides[dim] = static_cast<asc::std::int64_t>(step);
        const auto extent = static_cast<asc::std::uint64_t>(extents.extent(dim));
        if (!checked_multiply(step, positive && extent == 0 ? asc::std::uint64_t{1} : extent, step)) {
            throw ::std::invalid_argument("DLPack dense strides are not representable");
        }
    }
    return strides;
}

template <class Layout, class E>
typename Layout::template mapping<E> dl_import_mapping(
    const E& extents, asc::std::array<asc::std::int64_t, E::rank()> strides, asc::std::int64_t origin)
{
    using Mapping = typename Layout::template mapping<E>;
    if constexpr (asc::std::is_same_v<Layout, layout_stride_relaxed>) {
        return Mapping(extents, typename Mapping::strides_type(strides), origin);
    } else if constexpr (asc::std::is_same_v<Layout, asc::std::layout_stride>) {
        const bool empty = empty_extents(extents);
        if (!valid_positive_strides(extents, strides)) {
            if (!empty) {
                throw ::std::invalid_argument("DLPack strides do not satisfy layout_stride");
            }
            strides = dl_dense_steps(extents, false, true);
        }
        if (empty) {
            // The standard constructor checks its span up to the first empty axis.
            auto budget = static_cast<asc::std::uint64_t>((asc::std::numeric_limits<asc::std::int64_t>::max)()) - 1;
            for (asc::std::size_t i = 0; i < E::rank() && extents.extent(i) != 0; ++i) {
                const auto step = static_cast<asc::std::uint64_t>(strides[i]);
                const auto positions = static_cast<asc::std::uint64_t>(extents.extent(i) - 1);
                if (positions > budget / step) {
                    throw ::std::invalid_argument("DLPack strided span is not representable");
                }
                budget -= positions * step;
            }
        }
        return Mapping(extents, strides);
    } else {
        const auto wanted = dl_dense_steps(extents, asc::std::is_same_v<Layout, asc::std::layout_left>, false);
        if (!empty_extents(extents) && wanted != strides) {
            throw ::std::invalid_argument("DLPack strides do not match the requested dense layout");
        }
        return Mapping(extents);
    }
}

template <class Element, asc::std::size_t Rank>
void dl_read_metadata(const DLTensor& tensor, asc::std::array<asc::std::int64_t, Rank>& shape,
    asc::std::array<asc::std::int64_t, Rank>& strides)
{
    static_assert(Rank <= 0x7fffffff);
    const auto dtype = dl_dtype<Element>();
    if (tensor.ndim != static_cast<asc::std::int32_t>(Rank) || tensor.dtype.code != dtype.code ||
        tensor.dtype.bits != dtype.bits || tensor.dtype.lanes != 1 ||
        (Rank != 0 && (tensor.shape == nullptr || tensor.strides == nullptr))) {
        throw ::std::invalid_argument("DLPack rank, element encoding or metadata does not match the view");
    }
    for (asc::std::size_t i = 0; i < Rank; ++i) {
        if (tensor.shape[i] < 0) {
            throw ::std::invalid_argument("DLPack extents must be nonnegative");
        }
        shape[i] = tensor.shape[i];
        strides[i] = tensor.strides[i];
    }
}

struct dl_addresses {
    asc::std::uintptr_t logical_zero;
    asc::std::uintptr_t first;
};

inline constexpr auto dl_max_offset =
    static_cast<asc::std::uint64_t>((asc::std::numeric_limits<asc::std::int64_t>::max)());

template <class Element, class E>
dl_addresses dl_checked_addresses(const DLTensor& tensor, const affine_bounds<E>& bounds)
{
    using Size = asc::std::uint64_t;
    using Address = asc::std::uintptr_t;
    Size before = 0, after = 0;
    Address logical_zero = 0, end = 0;
    const auto base = reinterpret_cast<Address>(tensor.data);
    if (!checked_multiply<Size>(bounds.down, sizeof(Element), before) ||
        !checked_multiply<Size>(bounds.up + 1, sizeof(Element), after) || before > dl_max_offset ||
        after > dl_max_offset - tensor.byte_offset ||
        !checked_add(base, static_cast<Address>(tensor.byte_offset), logical_zero) || logical_zero <= before ||
        logical_zero % alignof(Element) != 0 || !checked_add(logical_zero, static_cast<Address>(after), end)) {
        throw ::std::invalid_argument("DLPack byte range is misaligned or not representable");
    }
    return {logical_zero, static_cast<Address>(logical_zero - before)};
}

template <class View, bool Device>
View dl_import_nonempty(const DLTensor& tensor, const typename View::extents_type& extents,
    const asc::std::array<asc::std::int64_t, View::rank()>& strides)
{
    using Element = typename View::element_type;
    using L = typename View::layout_type;
    using Size = asc::std::uint64_t;
    using Offset = asc::std::int64_t;
    affine_bounds<typename View::extents_type> bounds;
    if (!tensor.data || tensor.byte_offset > dl_max_offset || !bounds.measure(extents, strides)) {
        throw ::std::invalid_argument("DLPack data, byte offset or strides are invalid");
    }
    const auto addresses = dl_checked_addresses<Element>(tensor, bounds);
#if asc_stl_lib_experimental_acl
    if constexpr (Device) {
        if (dl_pointer_device(tensor.data) != tensor.device.device_id) {
            throw ::std::invalid_argument("DLPack device id does not match the GM allocation");
        }
    }
#endif

    Size origin = 0;
    auto start = addresses.logical_zero;
    if constexpr (asc::std::is_same_v<L, layout_stride_relaxed>) {
        if constexpr (Device) {
            start = reinterpret_cast<asc::std::uintptr_t>(tensor.data);
            if (tensor.byte_offset % sizeof(Element) != 0 || start % alignof(Element) != 0) {
                throw ::std::invalid_argument("the GM byte offset must be an aligned element offset");
            }
            origin = tensor.byte_offset / sizeof(Element);
        } else {
            // Rebase inside the original Host allocation so reversed axes use nonnegative offsets.
            origin = bounds.down;
            start = addresses.first;
        }
    } else if (bounds.down != 0) {
        throw ::std::invalid_argument("a negative stride requires layout_stride_relaxed");
    }
    if (origin < bounds.down || bounds.up >= dl_max_offset - origin) {
        throw ::std::invalid_argument("the DLPack mapping would exceed its representable span");
    }
    return View(reinterpret_cast<typename View::data_handle_type>(start),
        dl_import_mapping<L>(extents, strides, static_cast<Offset>(origin)));
}

template <class View, bool Device>
View import_dlpack(const DLTensor& tensor)
{
    using Element = typename View::element_type;
    using E = typename View::extents_type;
    using L = typename View::layout_type;
    if constexpr (!dl_scalar<Element> || !dl_layout<L>) {
        throw ::std::invalid_argument("unsupported DLPack element type or layout");
    } else {
        asc::std::array<asc::std::int64_t, E::rank()> shape{}, strides{};
        dl_read_metadata<Element>(tensor, shape, strides);
        const E extents(shape);
        if (!empty_extents(extents)) {
            return dl_import_nonempty<View, Device>(tensor, extents, strides);
        }
        if constexpr (standard_mdspan_layout_v<L>) {
            asc::std::uint64_t count = 0;
            if (!extent_product(shape, count)) {
                throw ::std::invalid_argument("DLPack extents are not representable by the requested layout");
            }
        }
        return View(nullptr, dl_import_mapping<L>(extents, strides, 0));
    }
}

}  // namespace asc::detail

namespace asc {

template <class T, asc::std::size_t Rank, class L = layout_stride_relaxed>
host_mdspan<T, asc::std::dims<Rank, asc::std::int64_t>, L> to_host_mdspan(const DLTensor& tensor)
{
    if (tensor.device.device_type != kDLCPU || tensor.device.device_id != 0) {
        throw ::std::invalid_argument("a Host DLPack view requires kDLCPU with device id zero");
    }
    return detail::import_dlpack<host_mdspan<T, asc::std::dims<Rank, asc::std::int64_t>, L>, false>(tensor);
}

#if asc_stl_lib_experimental_acl
template <class T, asc::std::size_t Rank, class L = layout_stride_relaxed>
asc::std::mdspan<T, asc::std::dims<Rank, asc::std::int64_t>, L, device_accessor<asc::std::default_accessor<T>>>
to_device_mdspan(const DLTensor& tensor)
{
    if (tensor.device.device_type != kDLExtDev || tensor.device.device_id < 0) {
        throw ::std::invalid_argument("an Ascend DLPack view requires kDLExtDev with a valid NPU id");
    }
    using View =
        asc::std::mdspan<T, asc::std::dims<Rank, asc::std::int64_t>, L, device_accessor<asc::std::default_accessor<T>>>;
    return detail::import_dlpack<View, true>(tensor);
}
#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_mdspan_dlpack

#endif  // asc_stl_lib_experimental_mdspan_dlpack_import_h
