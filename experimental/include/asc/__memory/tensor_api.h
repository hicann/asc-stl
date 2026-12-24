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

#ifndef asc_stl_lib_experimental_memory_tensor_api_h
#define asc_stl_lib_experimental_memory_tensor_api_h

#include <asc/__config>

#if asc_stl_lib_detail_simd_compilation() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && \
    __has_include(<tensor_api/tensor.h>)
#include "address_space.h"
#include <tensor_api/tensor.h>
#include <asc/numeric>
#include <asc/std/span>
#include <asc/std/type_traits>

namespace asc {
namespace detail {

// Preserve the rank-one overload: a static stride must be one.
template <class S, class = void>
struct span_tensor_stride : asc::std::is_integral<S> {};

template <class S>
struct span_tensor_stride<S, asc::std::void_t<decltype(S::value)>> : asc::std::bool_constant<S::value == 1> {};

template <class Layout>
inline constexpr bool span_tensor_layout = false;

template <class N, class S, class Info>
inline constexpr bool span_tensor_layout<te::layout<te::shape<N>, te::stride<S>, Info>> =
    !te::Std::is_tuple_v<N> && span_tensor_stride<S>::value;

// Flat multidimensional layouts carry one scalar extent and stride per axis.
template <class... N, class... S, class Info>
inline constexpr bool span_tensor_layout<te::layout<te::shape<N...>, te::stride<S...>, Info>> = sizeof...(N) > 1 &&
    sizeof...(N) == sizeof...(S) && (!te::Std::is_tuple_v<N> && ...) && (!te::Std::is_tuple_v<S> && ...);

template <class T>
inline constexpr bool span_tensor_element = !te::is_b4_type<asc::std::remove_cv_t<T>>;

// Require the physical pointer qualifier as well as the engine's location tag.
template <class E>
inline constexpr auto tensor_pointer_kind = memory_pointer_kind<typename E::iterator::iterator>;

template <class Tensor, class T, asc::std::size_t... I>
__aicore__ inline asc::std::span<T> row_major_elements(
    const Tensor& tensor, T* start, te::Std::index_sequence<I...>) noexcept
{
    const auto& shape = tensor.shape();
    const auto& stride = tensor.stride();
    if (((te::get<I>(shape) < 0) || ...)) {
        return {};
    }
    if (((te::get<I>(shape) == 0) || ...)) {
        return {start, asc::std::size_t{0}};
    }

    using size_type = asc::std::size_t;
    const size_type extents[] = {static_cast<size_type>(te::get<I>(shape))...};
    const size_type strides[] = {static_cast<size_type>(te::get<I>(stride))...};
    size_type count = 1;
    for (size_type axis = sizeof...(I); axis != 0; --axis) {
        const auto extent = extents[axis - 1];
        // A singleton axis never advances the address.
        if ((extent > 1 && strides[axis - 1] != count) || asc::mul_overflow(count, extent, count)) {
            return {};
        }
    }
    return {start, count};
}

template <class Tensor, class T>
__aicore__ inline asc::std::span<T> tensor_elements(const Tensor& tensor, T* start) noexcept
{
    if constexpr (Tensor::rank == 1) {
        if (te::get<0>(tensor.shape()) < 0 || te::get<0>(tensor.stride()) != 1) {
            return {};
        }
        return {start, static_cast<asc::std::size_t>(tensor.size())};
    } else {
        return row_major_elements(tensor, start, te::Std::make_index_sequence<Tensor::rank>{});
    }
}

template <class Tensor>
struct tensor_span_access {
    using element_type = asc::std::remove_pointer_t<decltype(asc::std::declval<const Tensor&>().data().get())>;

    __aicore__ static inline auto view(const Tensor& tensor) noexcept
    {
        return tensor_elements(tensor, tensor.data().get());
    }
};

template <class E, class L, class Location, memory_address_kind Kind>
inline constexpr bool compatible_span_tensor =
    span_tensor_layout<L> && asc::std::is_same_v<te::get_mem_location<E>, Location> && tensor_pointer_kind<E> == Kind &&
    span_tensor_element<typename E::element_type>;

}  // namespace detail
}  // namespace asc

CANN_ASC_STL_BEGIN_NAMESPACE
namespace __span_detail {
template <class E, class L>
struct tensor_access<te::global_tensor<E, L>,
    enable_if_t<
        ::asc::detail::compatible_span_tensor<E, L, te::location::gm, ::asc::detail::memory_address_kind::global>>>
    : ::asc::detail::tensor_span_access<te::global_tensor<E, L>> {};

template <class E, class L>
struct tensor_access<te::local_tensor<E, L>,
    enable_if_t<::asc::detail::compatible_span_tensor<E, L, te::location::ub,
        ::asc::detail::memory_address_kind::unified_buffer>>>
    : ::asc::detail::tensor_span_access<te::local_tensor<E, L>> {};
}  // namespace __span_detail

template <class Tensor>
asc_stl_lib_host_device span(const Tensor&) -> span<typename __span_detail::tensor_access<Tensor>::element_type>;
CANN_ASC_STL_END_NAMESPACE

namespace asc {
template <class T, asc::std::size_t Extent, asc::std::enable_if_t<detail::span_tensor_element<T>, int> = 0>
__aicore__ inline auto as_tensor(asc::std::span<__gm__ T, Extent> src) noexcept
{
    return te::make_tensor(
        te::make_mem_ptr<te::location::gm>(src.data()), te::make_shape(src.size()), te::make_stride(te::_1{}));
}

template <class T, asc::std::size_t Extent, asc::std::enable_if_t<detail::span_tensor_element<T>, int> = 0>
__aicore__ inline constexpr auto as_tensor(asc::std::span<__ubuf__ T, Extent> src) noexcept
{
    // The SDK factories are AIV-only. The constexpr view constructors also work inside a VF.
    using Pointer = te::hardware_mem_ptr<te::location::ub, __ubuf__ T*>;
    using Engine = te::view_engine<Pointer>;
    auto layout = te::make_layout(te::make_shape(src.size()), te::make_stride(te::_1{}));
    return te::local_tensor<Engine, decltype(layout)>{Engine{Pointer{src.data()}}, layout};
}

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_memory_tensor_api_h
