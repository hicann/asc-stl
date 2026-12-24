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

#ifndef asc_stl_lib_experimental_memory_vector_access_h
#define asc_stl_lib_experimental_memory_vector_access_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#if defined(ASC_STL_HAS_TE_INDEXED_ACCESS)
#error "Use asc_stl_lib_experimental_has_te_indexed_access instead"
#endif

#include <asc/std/span>
#include <asc/std/type_traits>
#if asc_stl_lib_detail_simd_compilation() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && \
    __has_include(<asc/__simd_types/vector_mask.h>)
#include <asc/__simd_types/vector_mask.h>
#include <c_api/asc_simd.h>

#ifndef asc_stl_lib_experimental_has_te_indexed_access
#define asc_stl_lib_experimental_has_te_indexed_access 0
#endif
#if asc_stl_lib_experimental_has_te_indexed_access
#include "tensor_api.h"
#include <tensor_api/experimental/vector_ops.h>
#endif

namespace asc {

namespace detail {

template <class T>
using vector_index_t = asc::std::conditional_t<sizeof(T) <= 2, asc::std::uint16_t, asc::std::uint32_t>;

template <class T, class Index>
__simd_callee__ native_register_t<vector_index_t<T>> as_index(vector_value<Index> indices) noexcept
{
    static_assert(sizeof(Index) == sizeof(vector_index_t<T>) && asc::std::is_integral_v<Index>,
        "vector index width must match the element width");
    return (native_register_t<vector_index_t<T>>)register_access::get(indices);
}

#if asc_stl_lib_experimental_has_te_indexed_access
// The Tensor API element-mode overloads accept these native element/index combinations.
template <class T>
inline constexpr bool te_indexed_element =
    te::Std::is_one_of_v<T, int8_t, uint8_t, int16_t, uint16_t, int32_t, uint32_t, half, bfloat16_t, float>;

template <class T, class Index>
__simd_callee__ inline auto tensor_indices(vector_value<Index> indices) noexcept
{
    te::experimental::reg_tensor<vector_index_t<T>> result;
    result.reg = as_index<T>(indices);
    return result;
}
#endif

template <class T>
__simd_callee__ native_register_t<vector_index_t<T>> consecutive_indices() noexcept
{
    using Index = vector_index_t<T>;
    using Signed = asc::std::make_signed_t<Index>;
    native_register_t<Signed> signed_indices;
    asc_arange(signed_indices, Signed{0});
    return (native_register_t<Index>)signed_indices;
}

template <class T>
__simd_callee__ vector_value<vector_index_t<T>> strided_indices(
    asc::std::size_t offset, asc::std::ptrdiff_t stride) noexcept
{
    using Index = vector_index_t<T>;
    auto indices = consecutive_indices<T>();
    auto all = sizeof(Index) == 2 ? asc_create_mask_b16(PAT_ALL) : asc_create_mask_b32(PAT_ALL);
    asc_mul_scalar(indices, indices, static_cast<Index>(stride), all);
    asc_add_scalar(indices, indices, static_cast<Index>(offset), all);
    return register_access::make<Index>(indices);
}

// A native gather index is an element offset from the supplied base pointer.
template <class T>
__simd_callee__ inline asc::std::size_t vector_base(asc::std::size_t offset, asc::std::ptrdiff_t stride) noexcept
{
    using Index = vector_index_t<T>;
    constexpr auto max_index = static_cast<asc::std::size_t>(static_cast<Index>(~Index{0}));
    if (stride >= 0) {
        return offset;
    }
    return offset > max_index ? offset - max_index : 0;
}

}  // namespace detail

template <class T, class Index>
__simd_callee__ inline vector_value<T> gather(
    asc::std::span<__ubuf__ const T> src, vector_value<Index> indices, vector_mask active) noexcept
{
#if asc_stl_lib_experimental_has_te_indexed_access
    if constexpr (detail::te_indexed_element<T>) {
        if (reinterpret_cast<asc::std::uintptr_t>(src.data()) % 32 == 0) {
            // The SDK gather takes a mutable UB pointer even though it only loads.
            auto tensor = as_tensor(asc::std::span<__ubuf__ T>(const_cast<__ubuf__ T*>(src.data()), src.size()));
            te::experimental::reg_tensor<bool> mask;
            mask.reg = detail::register_access::get(active);
            auto result = te::experimental::load_gather(tensor, detail::tensor_indices<T>(indices), mask);
            return detail::register_access::make<T>(result.reg);
        }
    }
#endif
    detail::native_register_t<T> output;
    asc_duplicate_scalar(output, detail::register_element_t<T>{});
    asc_gather(output, const_cast<__ubuf__ T*>(src.data()), detail::as_index<T>(indices),
        detail::register_access::get(active));
    return detail::register_access::make<T>(output);
}

template <class T, class Index>
__simd_callee__ inline void scatter(
    asc::std::span<__ubuf__ T> dst, vector_value<Index> indices, vector_value<T> value, vector_mask active) noexcept
{
#if asc_stl_lib_experimental_has_te_indexed_access
    if constexpr (detail::te_indexed_element<T>) {
        if (reinterpret_cast<asc::std::uintptr_t>(dst.data()) % 32 == 0) {
            auto tensor = as_tensor(dst);
            te::experimental::reg_tensor<T> src(detail::register_access::get(active));
            src.reg = detail::register_access::get(value);
            te::experimental::store_scatter(tensor, src, detail::tensor_indices<T>(indices));
            return;
        }
    }
#endif
    asc_scatter(dst.data(), detail::register_access::get(value), detail::as_index<T>(indices),
        detail::register_access::get(active));
}

template <class T>
__simd_callee__ inline vector_value<T> load_vector(asc::std::span<__ubuf__ const T> src, asc::std::size_t offset,
    asc::std::ptrdiff_t stride, vector_mask active) noexcept
{
    if (src.empty()) {
        detail::native_register_t<T> zero;
        asc_duplicate_scalar(zero, detail::register_element_t<T>{});
        return detail::register_access::make<T>(zero);
    }
    const auto base = detail::vector_base<T>(offset, stride);
    return gather(asc::std::span<__ubuf__ const T>(src.data() + base, src.size() - base),
        detail::strided_indices<T>(offset - base, stride), active);
}

template <class T>
__simd_callee__ inline void store_vector(asc::std::span<__ubuf__ T> dst, asc::std::size_t offset,
    asc::std::ptrdiff_t stride, vector_value<T> value, vector_mask active) noexcept
{
    if (!dst.empty()) {
        const auto base = detail::vector_base<T>(offset, stride);
        scatter(asc::std::span<__ubuf__ T>(dst.data() + base, dst.size() - base),
            detail::strided_indices<T>(offset - base, stride), value, active);
    }
}

template <class T>
__simd_callee__ inline vector_value<T> load_interleaved_zero(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, vector_mask active) noexcept
{
    using Index = detail::vector_index_t<T>;
    auto indices = detail::consecutive_indices<T>();
    auto all = sizeof(Index) == 2 ? asc_create_mask_b16(PAT_ALL) : asc_create_mask_b32(PAT_ALL);
    auto selected = detail::register_access::get(active);
    if constexpr (sizeof(T) != 1) {
        auto odd = detail::register_access::get(mask_from_bits<Index>(indices));
        vector_bool even;
        asc_not(even, odd, all);
        asc_and(selected, selected, even, all);
        asc_shiftright_scalar(indices, indices, int16_t{1}, all);
    }
    if (src.empty()) {
        return load_vector(src, 0, 1, active);
    }
    return gather(asc::std::span<__ubuf__ const T>(src.data() + offset, src.size() - offset),
        detail::register_access::make<Index>(indices), detail::register_access::make_mask(selected));
}
}  // namespace asc

#endif

#endif  // asc_stl_lib_experimental_memory_vector_access_h
