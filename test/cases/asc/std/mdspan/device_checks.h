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

#ifndef asc_stl_lib_guard_test_cases_asc_std_mdspan_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_mdspan_device_checks_h

#include <asc/std/mdspan>

#include "layout_checks.h"

#include "support/deduced_shapes.h"

namespace asc_stl_test_mdspan {
asc_stl_lib_api asc_stl_lib_detail_force_inline bool check_padded_slices(int (&values)[5])
{
    namespace s = ::asc::std;
    using shape = s::extents<int, 2, 2>;
    using padded = s::mdspan<int, shape, s::layout_stride>;
    s::array<int, 2> wide{{3, 1}}, tight{{2, 1}};
    padded with_gap(values, s::layout_stride::mapping<shape>(shape{}, wide));
    const padded without_gap(values, s::layout_stride::mapping<shape>(shape{}, tight));
    if (with_gap.is_exhaustive() || !without_gap.is_exhaustive() || !with_gap.is_unique() || !with_gap.is_strided() ||
        with_gap.stride(0) != 3 || with_gap.mapping().required_span_size() != 5)
        return false;
    if (&(with_gap = without_gap) != &with_gap || !with_gap.is_exhaustive() || with_gap.stride(0) != 2)
        return false;
    s::array<int, 2> corner{{1, 1}};
    if (&with_gap[corner] != values + 3 || &with_gap.accessor().access(with_gap.data_handle(), 3) != values + 3)
        return false;
    s::mdspan<int, s::extents<int>> scalar(values);
    s::array<int, 0> indices{};
    return scalar.rank() == 0 && scalar.rank_dynamic() == 0 && scalar.size() == 1 && !scalar.empty() &&
        &scalar[indices] == values && &s::submdspan(scalar)() == values;
}

asc_stl_lib_api bool slice_boundaries(int seed)
{
    namespace s = ::asc::std;
    int values[] = {seed, 0, 0, -seed, seed + 1};
    using one_axis = s::dextents<int, 1>;
    s::mdspan<int, one_axis> line(values, 5);
    const s::strided_slice<int, int, int> one_element{3, 2, 4};
    const auto slice_shape = s::submdspan_extents(line.extents(), one_element);
    const auto one = s::submdspan(line, one_element);
    if (slice_shape.extent(0) != 1 || one.extents() != slice_shape || one.stride(0) != 1 || &one[0] != values + 3 ||
        one[0] != -seed)
        return false;
    const auto every_other = s::submdspan(line, s::strided_slice<int, int, int>{0, 5, 2});
    if (every_other.extent(0) != 3 || every_other.stride(0) != 2 || &every_other[2] != values + 4)
        return false;
    const s::pair<int, int> last{5, 5};
    const auto none = s::submdspan_mapping(line.mapping(), last);
    const auto empty = s::submdspan(line, last);
    if (none.offset != 5 || none.mapping.required_span_size() != 0 || !empty.empty() ||
        empty.data_handle() != values + 5)
        return false;
    const auto whole = s::submdspan(line, s::full_extent);
    if (whole.data_handle() != values || whole.size() != 5 || &whole[4] != values + 4)
        return false;

    return check_padded_slices(values);
}

asc_stl_lib_api void check_accessor_types()
{
    namespace s = asc::std;
    using aligned = s::aligned_accessor<const int, 32>;
    using plain = s::default_accessor<int>;
    using read_only = s::default_accessor<const int>;
    using shape_type = s::extents<short, 2, s::dynamic_extent>;
    using view_type = s::mdspan<const int, shape_type, s::layout_left, aligned>;
    static_assert(
        aligned::byte_alignment == 32 && s::aligned_accessor<int, alignof(int)>::byte_alignment == alignof(int));
    static_assert(s::is_same_v<aligned::data_handle_type, const int*>);
    static_assert(s::is_same_v<aligned::element_type, const int>);
    static_assert(s::is_same_v<aligned::offset_policy, read_only>);
    static_assert(s::is_same_v<aligned::reference, const int&>);
    static_assert(s::is_same_v<plain::data_handle_type, int*>);
    static_assert(s::is_same_v<read_only::element_type, const int>);
    static_assert(s::is_same_v<plain::offset_policy, plain>);
    static_assert(s::is_same_v<read_only::reference, const int&>);
    static_assert(s::is_same_v<shape_type::index_type, short>);
    static_assert(s::is_same_v<shape_type::rank_type, s::size_t>);
    static_assert(s::is_same_v<shape_type::size_type, unsigned short>);
    static_assert(s::is_same_v<view_type::accessor_type, aligned>);
    static_assert(s::is_same_v<view_type::data_handle_type, const int*>);
    static_assert(s::is_same_v<view_type::element_type, const int>);
    static_assert(s::is_same_v<view_type::extents_type, shape_type>);
    static_assert(s::is_same_v<view_type::index_type, short>);
    static_assert(s::is_same_v<view_type::layout_type, s::layout_left>);
    static_assert(s::is_same_v<view_type::mapping_type, s::layout_left::mapping<shape_type>>);
    static_assert(s::is_same_v<view_type::rank_type, s::size_t>);
    static_assert(s::is_same_v<view_type::reference, const int&>);
    static_assert(s::is_same_v<view_type::size_type, unsigned short>);
    static_assert(s::is_same_v<view_type::value_type, int>);
    static_assert(s::is_same_v<s::dims<0, short>, s::extents<short>> && s::dims<2, short>::rank_dynamic() == 2);
    static_assert(s::is_same_v<decltype(s::full_extent), const s::full_extent_t> &&
        !s::is_constructible_v<s::full_extent_t, int>);
}

asc_stl_lib_api int check_mixed_extents(int seed)
{
    using mixed = asc::std::extents<int, 2, asc::std::dynamic_extent>;
    using dense = asc::std::mdspan<int, mixed>;
    static_assert(mixed::rank() == 2 && mixed::rank_dynamic() == 1);
    static_assert(mixed::static_extent(0) == 2 && dense::static_extent(1) == asc::std::dynamic_extent);
    static_assert(dense::is_always_unique() && dense::is_always_strided() && dense::is_always_exhaustive());
    using strided = asc::std::mdspan<int, mixed, asc::std::layout_stride>;
    static_assert(strided::is_always_unique() && strided::is_always_strided() && !strided::is_always_exhaustive());
    const mixed shape_with_padding(seed - 4);
    if (shape_with_padding.extent(0) != 2 || shape_with_padding.extent(1) != 3)
        return 10;
    return 0;
}

template <class LeftType, class RightType, class PaddedType, class StorageType, class ExtType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_indexing(
    LeftType& left, RightType& right, PaddedType& padded, StorageType& storage, ExtType& ext)
{
    const int rows = ext.extent(0);
    const int cols = ext.extent(1);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            asc::std::array<int, 2> indices{{i, j}};
            asc::std::span<int, 2> span(indices);
            if (&left(i, j) != storage + j * rows + i || &right[indices] != storage + i * cols + j ||
                &padded[span] != storage + i * 7 + j ||
                &padded.accessor().access(padded.data_handle(), i * 7 + j) != &padded(i, j))
                return 2;
        }
    }
    return 0;
}

template <class RightType, class LeftType, class PaddedType, class ExtType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_shape_properties(
    RightType& right, LeftType& left, PaddedType& padded, ExtType& ext)
{
    const int rows = ext.extent(0);
    const int cols = ext.extent(1);
    if (right.rank() != 2 || right.rank_dynamic() != 2 || right.extents() != ext ||
        right.size() != static_cast<unsigned>(rows * cols) || right.empty() != (rows * cols == 0) ||
        !left.is_unique() || !right.is_exhaustive() || !padded.is_strided() || padded.stride(0) != 7 ||
        padded.mapping().required_span_size() != (rows && cols ? (rows - 1) * 7 + cols : 0))
        return 1;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    check_accessor_types();
    if (!slice_boundaries(seed))
        return 30;
    if (int result = check_deduced_shapes())
        return 20 + result;
    if (int result = check_layout(seed))
        return 20 + result;
    using shape = asc::std::dextents<int, 2>;
    int storage[32]{};
    if (const int failure = check_mixed_extents(seed))
        return failure;
    for (int rows = 0; rows <= 3; ++rows) {
        for (int cols = 0; cols <= 4; ++cols) {
            shape ext(rows, cols);
            asc::std::mdspan<int, shape, asc::std::layout_left> left(storage, ext);
            asc::std::mdspan<int, shape> right(storage, rows, cols);
            asc::std::array<int, 2> strides{{7, 1}};
            asc::std::layout_stride::mapping<shape> mapping(ext, strides);
            asc::std::mdspan<int, shape, asc::std::layout_stride> padded(storage, mapping);
            if (const int failure = check_shape_properties(right, left, padded, ext))
                return failure;
            if (const int failure = check_indexing(left, right, padded, storage, ext))
                return failure;
            if (rows && cols) {
                auto column = asc::std::submdspan(padded, asc::std::full_extent, cols - 1);
                column(rows - 1) = seed + 12;
                if (storage[(rows - 1) * 7 + cols - 1] != 19 || column.extent(0) != rows)
                    return 3;
            }
        }
    }
    asc::std::mdspan<int, asc::std::extents<int>> scalar(storage);
    return scalar.size() == 1 && !scalar.empty() && &scalar() == storage ? 0 : 4;
}
}  // namespace asc_stl_test_mdspan

#endif  // asc_stl_lib_guard_test_cases_asc_std_mdspan_device_checks_h
