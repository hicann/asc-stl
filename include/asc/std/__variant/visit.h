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

#ifndef asc_stl_lib_guard_std_detail_variant_visit_h
#define asc_stl_lib_guard_std_detail_variant_visit_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__fwd/variant.h>
#include <asc/std/__type_traits/common_type.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_convertible.h>
#include <asc/std/__type_traits/is_reference.h>
#include <asc/std/__type_traits/remove_cvref.h>
#include <asc/std/__type_traits/remove_reference.h>
#include <asc/std/__type_traits/void_t.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/integer_sequence.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__utility/unreachable.h>
#include <asc/std/__variant/get.h>
#include <asc/std/__variant/variant.h>
#include <asc/std/__variant/variant_access.h>
#include <asc/std/__variant/variant_visit.h>

CANN_ASC_STL_BEGIN_NAMESPACE

// A valueless variant terminates here before dispatch (this variant
// implementation does not introduce bad_variant_access; a trap is the
// fallback, mirroring the out-of-bounds handling in get.h).
template <class... Variants>
CANN_ASC_STL_API constexpr void __visit_check_valueless(const Variants&... variants)
{
    ((variants.valueless_by_exception() ? __builtin_trap() : static_cast<void>(0)), ...);
}

// Visitor with one resolved alternative bound in: visitor(bound alternative..., trailing arguments...).
template <class Visitor, class Alternative>
struct __visit_bound_visitor {
    Visitor&& visitor;
    Alternative&& alternative;

    template <class... Args>
    CANN_ASC_STL_API constexpr decltype(auto) operator()(Args&&... args) const
    {
        return ::asc::std::invoke(::asc::std::forward<Visitor>(visitor), ::asc::std::forward<Alternative>(alternative),
            ::asc::std::forward<Args>(args)...);
    }
};

// Unary case: the common type of invoking the visitor on every alternative
// with the argument's value category.
template <class Visitor, class Variant, size_t... Indices>
CANN_ASC_STL_API auto __visit_common_last(__tuple_indices<Indices...>)
    -> common_type_t<
        __invoke_result_t<Visitor, decltype(__variant_get_alt<Indices>(::asc::std::declval<Variant>()))>...>;

// Multi-argument recursion layer: bind the first variant's alternatives one
// by one, then compute the common type recursively over the remaining variants.
template <class Visitor, class Variant, class... Rest>
struct __visit_common;

template <class Visitor, class Variant, class... Rest, size_t... Indices>
CANN_ASC_STL_API auto __visit_common_step(__tuple_indices<Indices...>)
    -> common_type_t<typename __visit_common<
        __visit_bound_visitor<Visitor, decltype(__variant_get_alt<Indices>(::asc::std::declval<Variant>()))>,
        Rest...>::type...>;

template <class Visitor, class Variant, class... Rest>
struct __visit_common {
    using type = decltype(::asc::std::__visit_common_step<Visitor, Variant, Rest...>(
        __make_indices_imp<variant_size_v<remove_cvref_t<Variant>>, 0>{}));
};

template <class Visitor, class Variant>
struct __visit_common<Visitor, Variant> {
    using type = decltype(::asc::std::__visit_common_last<Visitor, Variant>(
        __make_indices_imp<variant_size_v<remove_cvref_t<Variant>>, 0>{}));
};

// Dispatch directly to the requested result type so explicit reference
// results never bind to an intermediate common-type value.
template <class Result, __SIZE_TYPE__ Index, class Visitor, class Variant, class... Rest>
CANN_ASC_STL_API constexpr Result __visit_n(Visitor&& visitor, Variant&& value, Rest&&... rest)
{
    if (value.index() == Index) {
        if constexpr (sizeof...(Rest) == 0) {
            if constexpr (is_reference_v<Result>) {
                using Raw = decltype(::asc::std::__variant_visit_at<Index>(
                    ::asc::std::forward<Visitor>(visitor), ::asc::std::forward<Variant>(value)));
                static_assert(
                    is_reference_v<Raw> && is_convertible_v<remove_reference_t<Raw>*, remove_reference_t<Result>*>,
                    "visit reference result must refer to the visitor's original object");
            }
            return static_cast<Result>(::asc::std::__variant_visit_at<Index>(
                ::asc::std::forward<Visitor>(visitor), ::asc::std::forward<Variant>(value)));
        } else {
            auto&& alt = __variant_get_alt<Index>(::asc::std::forward<Variant>(value));
            __visit_bound_visitor<Visitor, decltype(alt)> bound{
                ::asc::std::forward<Visitor>(visitor), ::asc::std::forward<decltype(alt)>(alt)};
            return ::asc::std::__visit_n<Result, 0>(bound, ::asc::std::forward<Rest>(rest)...);
        }
    }
    if constexpr (Index + 1 < variant_size_v<remove_cvref_t<Variant>>) {
        return ::asc::std::__visit_n<Result, Index + 1>(::asc::std::forward<Visitor>(visitor),
            ::asc::std::forward<Variant>(value), ::asc::std::forward<Rest>(rest)...);
    } else {
        asc_stl_lib_detail_unreachable();
    }
}

// Reserve visit<R>(visitor) for the explicit-result overload even when R is the visitor type.
template <class... Explicit, class Visitor, enable_if_t<sizeof...(Explicit) == 0, int> = 0>
CANN_ASC_STL_API constexpr invoke_result_t<Visitor> visit(Visitor&& visitor)
{
    return ::asc::std::invoke(::asc::std::forward<Visitor>(visitor));
}
template <class Visitor, class Variant>
CANN_ASC_STL_API constexpr decltype(auto) visit(Visitor&& visitor, Variant&& value)
{
    ::asc::std::__visit_check_valueless(value);
    using Result = typename __visit_common<Visitor, Variant>::type;
    return ::asc::std::__visit_n<Result, 0>(::asc::std::forward<Visitor>(visitor), ::asc::std::forward<Variant>(value));
}
template <class Visitor, class Left, class Right>
CANN_ASC_STL_API constexpr decltype(auto) visit(Visitor&& visitor, Left&& left, Right&& right)
{
    ::asc::std::__visit_check_valueless(left, right);
    using Result = typename __visit_common<Visitor, Left, Right>::type;
    return ::asc::std::__visit_n<Result, 0>(
        ::asc::std::forward<Visitor>(visitor), ::asc::std::forward<Left>(left), ::asc::std::forward<Right>(right));
}
template <class Visitor, class First, class Second, class... Rest, enable_if_t<sizeof...(Rest) >= 1, int> = 0>
CANN_ASC_STL_API constexpr auto visit(Visitor&& visitor, First&& first, Second&& second, Rest&&... rest)
{
    ::asc::std::__visit_check_valueless(first, second, rest...);
    using Result = typename __visit_common<Visitor, First, Second, Rest...>::type;
    return ::asc::std::__visit_n<Result, 0>(::asc::std::forward<Visitor>(visitor), ::asc::std::forward<First>(first),
        ::asc::std::forward<Second>(second), ::asc::std::forward<Rest>(rest)...);
}
template <class Result, class Visitor, class... Variants>
CANN_ASC_STL_API constexpr Result visit(Visitor&& visitor, Variants&&... variants)
{
    if constexpr (sizeof...(Variants) == 0) {
        return ::asc::std::invoke_r<Result>(::asc::std::forward<Visitor>(visitor));
    } else {
        ::asc::std::__visit_check_valueless(variants...);
        return ::asc::std::__visit_n<Result, 0>(
            ::asc::std::forward<Visitor>(visitor),        // NOLINT(build/include_what_you_use)
            ::asc::std::forward<Variants>(variants)...);  // NOLINT(build/include_what_you_use)
    }
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_variant_visit_h
