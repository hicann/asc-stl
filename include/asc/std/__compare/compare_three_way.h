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

#ifndef asc_stl_lib_guard_std_detail_compare_compare_three_way_h
#define asc_stl_lib_guard_std_detail_compare_compare_three_way_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__compare/compare_fallback.h>
#include <asc/std/__compare/ordering.h>
#include <asc/std/__type_traits/is_arithmetic.h>
#include <asc/std/__type_traits/is_floating_point.h>
#include <asc/std/__type_traits/remove_cvref.h>

#if CANN_ASC_STL_DETAIL_HAS_THREE_WAY_COMPARISON() && !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
#if __has_include(<compare>)
#include <compare>
#endif
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

// The three-way comparison call operator is language-level C++20: it is
// exposed only in C++20-or-newer modes, matching the conditional exposure
// rule for language-only facilities. C++17 parses the header without the
// callable surface.
#if CANN_ASC_STL_DETAIL_HAS_THREE_WAY_COMPARISON()
struct compare_three_way {
    template <class T, class U>
    CANN_ASC_STL_API constexpr auto operator()(T&& left, U&& right) const
    {
#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() || !defined(__cpp_lib_three_way_comparison)
        // Built-in <=> requires the native standard library's comparison categories.
        // The device library supplies its own categories for arithmetic operands.
        if constexpr (is_arithmetic_v<remove_cvref_t<T>> && is_arithmetic_v<remove_cvref_t<U>>) {
            if constexpr (is_floating_point_v<remove_cvref_t<T>> || is_floating_point_v<remove_cvref_t<U>>) {
                return detail::partial_synthesize(left, right);
            } else {
                return detail::strong_synthesize(left, right);
            }
        } else {
            return static_cast<T&&>(left) <=> static_cast<U&&>(right);
        }
#else
        return static_cast<T&&>(left) <=> static_cast<U&&>(right);
#endif
    }
};
#endif

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_compare_compare_three_way_h
