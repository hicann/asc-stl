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

#ifndef asc_stl_lib_experimental_functional_zip_function_h
#define asc_stl_lib_experimental_functional_zip_function_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "../__detail/tuple_access.h"
#include <asc/std/functional>
#include <asc/std/type_traits>
#include <asc/std/utility>

namespace asc::detail {

template <class T, class = void>
struct registered_tuple_arity {};

template <class T>
struct registered_tuple_arity<T, asc::std::void_t<decltype(asc::std::tuple_size<T>::value)>> : asc::std::tuple_size<T> {
};

template <class T, class = void>
struct tuple_arity : registered_tuple_arity<T> {};

template <class T>
struct tuple_arity<T, asc::std::void_t<decltype(T::arity)>> : asc::std::integral_constant<asc::std::size_t, T::arity> {
};

template <class Function, class Tuple, asc::std::size_t... I>
asc_stl_lib_experimental_host_device constexpr auto apply_zip(Function&& fn, Tuple&& args,
    asc::std::index_sequence<I...>) noexcept(noexcept(asc::std::invoke(static_cast<Function&&>(fn),
    detail::tuple_item<I>(static_cast<Tuple&&>(args))...))) -> decltype(asc::std::invoke(static_cast<Function&&>(fn),
                                                                detail::tuple_item<I>(static_cast<Tuple&&>(args))...))
{
    return asc::std::invoke(static_cast<Function&&>(fn), detail::tuple_item<I>(static_cast<Tuple&&>(args))...);
}

template <class Function, class Tuple,
    class Indices = asc::std::make_index_sequence<tuple_arity<asc::std::remove_cvref_t<Tuple>>::value>>
asc_stl_lib_experimental_host_device constexpr auto apply_zip(Function&& fn, Tuple&& args) noexcept(
    noexcept(detail::apply_zip(static_cast<Function&&>(fn), static_cast<Tuple&&>(args),
        Indices{}))) -> decltype(detail::apply_zip(static_cast<Function&&>(fn), static_cast<Tuple&&>(args), Indices{}))
{
    return detail::apply_zip(static_cast<Function&&>(fn), static_cast<Tuple&&>(args), Indices{});
}

}  // namespace asc::detail
namespace asc {

template <class F>
class zip_function {
    F function_;

public:
    template <class Fn = F, asc::std::enable_if_t<asc::std::is_default_constructible_v<Fn>, int> = 0>
    asc_stl_lib_experimental_host_device constexpr zip_function() noexcept(
        asc::std::is_nothrow_default_constructible_v<Fn>)
        : function_()
    {}

    template <class Fn,
        asc::std::enable_if_t<
            !asc::std::is_same_v<asc::std::decay_t<Fn>, zip_function> && asc::std::is_constructible_v<F, Fn&&>, int> =
            0>
    asc_stl_lib_experimental_host_device constexpr explicit zip_function(Fn&& fn) noexcept(
        asc::std::is_nothrow_constructible_v<F, Fn&&>)
        : function_(static_cast<Fn&&>(fn))
    {}

    template <class Tuple>
    asc_stl_lib_experimental_host_device constexpr auto operator()(Tuple&& args) & noexcept(noexcept(detail::apply_zip(
        function_, static_cast<Tuple&&>(args)))) -> decltype(detail::apply_zip(function_, static_cast<Tuple&&>(args)))
    {
        return detail::apply_zip(function_, static_cast<Tuple&&>(args));
    }

    template <class Tuple>
    asc_stl_lib_experimental_host_device constexpr auto operator()(Tuple&& args) const& noexcept(
        noexcept(detail::apply_zip(function_, static_cast<Tuple&&>(args)))) -> decltype(detail::apply_zip(function_,
                                                                                static_cast<Tuple&&>(args)))
    {
        return detail::apply_zip(function_, static_cast<Tuple&&>(args));
    }

    template <class Tuple>
    asc_stl_lib_experimental_host_device constexpr auto operator()(Tuple&& args) && noexcept(
        noexcept(detail::apply_zip(asc::std::move(function_), static_cast<Tuple&&>(args))))
        -> decltype(detail::apply_zip(asc::std::move(function_), static_cast<Tuple&&>(args)))
    {
        return detail::apply_zip(asc::std::move(function_), static_cast<Tuple&&>(args));
    }

    template <class Tuple>
    asc_stl_lib_experimental_host_device constexpr auto operator()(Tuple&& args) const&& noexcept(
        noexcept(detail::apply_zip(asc::std::move(function_), static_cast<Tuple&&>(args))))
        -> decltype(detail::apply_zip(asc::std::move(function_), static_cast<Tuple&&>(args)))
    {
        return detail::apply_zip(asc::std::move(function_), static_cast<Tuple&&>(args));
    }
};

template <class F>
asc_stl_lib_experimental_host_device zip_function(F&&) -> zip_function<asc::std::decay_t<F>>;

template <class F, asc::std::enable_if_t<asc::std::is_constructible_v<asc::std::decay_t<F>, F&&>, int> = 0>
asc_stl_lib_experimental_host_device constexpr zip_function<asc::std::decay_t<F>> make_zip_function(F&& fn) noexcept(
    asc::std::is_nothrow_constructible_v<asc::std::decay_t<F>, F&&>)
{
    return zip_function<asc::std::decay_t<F>>(static_cast<F&&>(fn));
}

}  // namespace asc

#endif  // asc_stl_lib_experimental_functional_zip_function_h
