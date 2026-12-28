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

#ifndef asc_stl_lib_guard_test_cases_asc_std_linalg_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_linalg_device_checks_h

#include <asc/std/linalg>

namespace asc_stl_test_linalg {
template <class CellsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_conjugated_access(CellsType& cells, int seed)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using z = s::complex<float>;
    const l::conjugated_accessor<s::default_accessor<z>> conjugate{};
    const l::conjugated_accessor<s::default_accessor<const z>> as_const(conjugate);
    const l::scaled_accessor<float, s::default_accessor<const z>> scale(-2.0F, as_const.nested_accessor());
    if (conjugate.access(cells, 1) != z(seed + 1, 1) || as_const.access(cells, 1) != z(seed + 1, 1) ||
        scale.access(cells, 1) != z(-2 * (seed + 1), 2))
        return 6;
    return 0;
}

template <class CellsType, class TransposedType, class RestoredType, class ScaledType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_complex_matrix_values(
    CellsType& cells, TransposedType& transposed, RestoredType& restored, ScaledType& scaled, int seed)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using z = s::complex<float>;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int index = i * 3 + j;
            const z expected(static_cast<float>(seed + index), static_cast<float>(2 - index));
            if (transposed.mapping()(j, i) != index || transposed.accessor().access(cells, index) != expected ||
                scaled.accessor().access(cells, index) != z(-2 * expected.real(), -2 * expected.imag()) ||
                restored.accessor().access(cells, restored.mapping()(i, j)) != cells[index] ||
                scaled.accessor().offset(cells, index) != cells + index ||
                transposed.accessor().offset(cells, index) != cells + index)
                return 1;
        }
    }
    if (scaled.accessor().scaling_factor() != -2.0F ||
        scaled.accessor().nested_accessor().access(cells, 0) != z(7, 2) ||
        transposed.accessor().nested_accessor().access(cells, 0) != z(7, -2) || l::conj_if_needed(17) != 17 ||
        l::conj_if_needed(z(5, 3)) != z(5, -3))
        return 2;
    return 0;
}

template <class MappingType, class OriginalType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_transposed_layout(
    MappingType& mapping, OriginalType& original)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using transposed_shape = s::extents<int, 3, 2>;
    using mapped = l::layout_transpose<s::layout_right>::mapping<transposed_shape>;
    if (mapping.extents().extent(0) != 3 || mapping.extents().extent(1) != 2 || mapping.stride(0) != 1 ||
        mapping.stride(1) != 3 || mapping.required_span_size() != 6 || mapping(2, 1) != 5 ||
        mapping.nested_mapping()(1, 2) != 5 || !mapping.is_unique() || !mapping.is_exhaustive() ||
        !mapping.is_strided() || !mapped::is_always_unique() || !mapped::is_always_exhaustive() ||
        !mapped::is_always_strided() || mapping != mapped(original))
        return 3;
    return 0;
}

template <class MatrixType, class CellsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_double_conjugation(MatrixType& matrix, CellsType& cells)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using z = s::complex<float>;
    const auto plain = l::conjugated(l::conjugated(matrix));
    static_assert(s::is_same_v<typename decltype(plain)::accessor_type, s::default_accessor<z>>);
    if (plain.data_handle() != cells || plain.accessor().access(cells, 5) != cells[5])
        return 8;
    return 0;
}

template <class CellsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_nested_accessors(CellsType& cells)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using z = s::complex<float>;
    using mutable_conjugate = l::conjugated_accessor<s::default_accessor<z>>;
    using const_conjugate = l::conjugated_accessor<s::default_accessor<const z>>;
    static_assert(s::is_same_v<mutable_conjugate::data_handle_type, z*> &&
        s::is_same_v<const_conjugate::data_handle_type, const z*>);
    static_assert(s::is_same_v<mutable_conjugate::element_type, const z>);
    static_assert(s::is_same_v<mutable_conjugate::offset_policy, mutable_conjugate>);
    static_assert(s::is_same_v<mutable_conjugate::reference, z> && !s::is_reference_v<mutable_conjugate::reference>);
    static_assert(s::is_same_v<l::layout_transpose<s::layout_right>::nested_layout_type, s::layout_right>);
    static_assert(s::is_same_v<l::layout_transpose<s::layout_left>::nested_layout_type, s::layout_left>);
    static_assert(!s::is_constructible_v<mutable_conjugate, const_conjugate>);
    const mutable_conjugate nested{s::default_accessor<z>{}};
    if (nested.offset(cells, 0) != cells || nested.offset(cells, 6) != cells + 6 ||
        &nested.nested_accessor().access(cells, 5) != cells + 5)
        return 9;
    return 0;
}

template <class RealType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_scale_conversion(
    asc::std::mdspan<int, asc::std::extents<int, 1, 1>>& one, RealType& real, int seed)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    const auto zero = l::scaled(0, one);
    const auto one_again = l::scaled(1, one);
    if (zero.accessor().scaling_factor() != 0 || zero.accessor().access(real, 0) != 0 ||
        one_again.accessor().access(real, 0) != -seed || zero.accessor().offset(real, 1) != real + 1)
        return 10;
    using scale_int = l::scaled_accessor<int, s::default_accessor<int>>;
    using scale_const = l::scaled_accessor<long, s::default_accessor<const int>>;
    static_assert(
        s::is_same_v<scale_int::data_handle_type, int*> && s::is_same_v<scale_const::data_handle_type, const int*>);
    static_assert(
        s::is_same_v<scale_int::element_type, const int> && s::is_same_v<scale_const::element_type, const long>);
    static_assert(
        s::is_same_v<scale_const::offset_policy, scale_const> && !s::is_same_v<scale_const::offset_policy, scale_int>);
    static_assert(s::is_same_v<scale_const::reference, long> && !s::is_reference_v<scale_const::reference>);
    static_assert(!s::is_constructible_v<scale_int, scale_const>);
    const scale_int neg{-1, one.accessor()};
    const scale_const wide(neg);
    if (wide.scaling_factor() != -1L || wide.access(real, 0) != seed || &wide.nested_accessor().access(real, 0) != real)
        return 11;
    return 0;
}

template <class EmptyType, class RuntimeMappingType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_empty_transpose(
    EmptyType& empty, RuntimeMappingType& runtime_mapping)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using dynamic = s::dextents<int, 2>;
    const s::layout_right::mapping<dynamic> empty_mapping(empty);
    const l::layout_transpose<s::layout_right>::mapping<dynamic> empty_t(empty_mapping);
    if (empty_t.required_span_size() != 0 || empty_t.extents().extent(1) != 0 ||
        empty_t.nested_mapping().extents().extent(0) != 0 || empty_t == runtime_mapping)
        return 12;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    namespace s = ::asc::std;
    namespace l = ::asc::std::linalg;
    using shape = s::extents<int, 2, 3>;
    using transposed_shape = s::extents<int, 3, 2>;
    using z = s::complex<float>;
    z cells[6];
    for (int i = 0; i < 6; ++i)
        cells[i] = z(static_cast<float>(seed + i), static_cast<float>(i - 2));
    s::mdspan<z, shape> matrix(cells, shape{});
    const auto transposed = l::conjugate_transposed(matrix);
    const auto restored = l::conjugate_transposed(transposed);
    const auto scaled = l::scaled(-2.0F, transposed);
    if (const int failure = check_conjugated_access(cells, seed))
        return failure;
    if (const int failure = check_complex_matrix_values(cells, transposed, restored, scaled, seed))
        return failure;
    const s::layout_right::mapping<shape> original(shape{});
    using mapped = l::layout_transpose<s::layout_right>::mapping<transposed_shape>;
    const mapped mapping(original);
    if (const int failure = check_transposed_layout(mapping, original))
        return failure;
    using dynamic = s::dextents<int, 2>;
    const dynamic empty(0, 3);
    const s::mdspan<z, dynamic> no_rows(cells, empty);
    const auto no_columns = l::transposed(no_rows);
    if (no_columns.extent(0) != 3 || no_columns.extent(1) != 0 || no_columns.size() != 0)
        return 4;
    const s::layout_right::mapping<dynamic> runtime_original(dynamic(2, 3));
    const l::layout_transpose<s::layout_right>::mapping<dynamic> runtime_mapping(runtime_original);
    if (!(runtime_mapping == mapping) || mapping != runtime_mapping)
        return 5;
    int real[] = {seed};
    s::mdspan<int, s::extents<int, 1, 1>> one(real, s::extents<int, 1, 1>{});
    auto same_real = l::conjugated(one);
    static_assert(s::is_same_v<decltype(same_real), decltype(one)>);
    same_real.accessor().access(real, 0) = -seed;
    if (one.accessor().access(real, 0) != -seed || l::conjugate_transposed(one).data_handle() != real)
        return 7;
    if (const int failure = check_double_conjugation(matrix, cells))
        return failure;
    if (const int failure = check_nested_accessors(cells))
        return failure;
    if (const int failure = check_scale_conversion(one, real, seed))
        return failure;
    if (const int failure = check_empty_transpose(empty, runtime_mapping))
        return failure;
    return 0;
}
}  // namespace asc_stl_test_linalg

#endif  // asc_stl_lib_guard_test_cases_asc_std_linalg_device_checks_h
