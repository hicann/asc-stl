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

#ifndef asc_stl_lib_guard_std_detail_algorithm_make_projected_h
#define asc_stl_lib_guard_std_detail_algorithm_make_projected_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/same_as.h>
#include <asc/std/__functional/identity.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__functional/reference_wrapper.h>
#include <asc/std/__type_traits/decay.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/integral_constant.h>
#include <asc/std/__type_traits/is_member_pointer.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>

CANN_ASC_STL_BEGIN_NAMESPACE

//  Whether _Tp behaves as the identity projection: identity itself or a reference_wrapper around it.
//  Inlined here because the identity header of this tree does not provide the trait.
template <class _Tp>
inline constexpr bool __is_identity_v = false;

template <>
inline constexpr bool __is_identity_v<identity> = true;
template <>
inline constexpr bool __is_identity_v<reference_wrapper<identity>> = true;
template <>
inline constexpr bool __is_identity_v<reference_wrapper<const identity>> = true;

template <class _Pred, class _Proj>
struct _ProjectedPred {
    _Pred& __pred;  // Can be a unary or a binary predicate.
    _Proj& __proj;

    CANN_ASC_STL_API constexpr _ProjectedPred(_Pred& __pred_arg, _Proj& __proj_arg)
        : __pred(__pred_arg), __proj(__proj_arg)
    {}

    template <class _Tp>
    CANN_ASC_STL_API constexpr invoke_result_t<_Pred&, invoke_result_t<_Proj&, _Tp>> operator()(_Tp&& __v) const
    {
        return ::asc::std::invoke(__pred, ::asc::std::invoke(__proj, ::asc::std::forward<_Tp>(__v)));
    }

    template <class _T1, class _T2>
    CANN_ASC_STL_API constexpr invoke_result_t<_Pred&, invoke_result_t<_Proj&, _T1>, invoke_result_t<_Proj&, _T2>>
    operator()(_T1&& __lhs, _T2&& __rhs) const
    {
        return ::asc::std::invoke(__pred, ::asc::std::invoke(__proj, ::asc::std::forward<_T1>(__lhs)),
            ::asc::std::invoke(__proj, ::asc::std::forward<_T2>(__rhs)));  // NOLINT(build/include_what_you_use)
    }
};

template <class _Pred, class _Proj,
    enable_if_t<!(!is_member_pointer_v<decay_t<_Pred>> && __is_identity_v<decay_t<_Proj>>), int> = 0>
CANN_ASC_STL_API constexpr _ProjectedPred<_Pred, _Proj> __make_projected(_Pred& __pred, _Proj& __proj)
{
    return _ProjectedPred<_Pred, _Proj>(__pred, __proj);
}

// Avoid creating the functor and just use the pristine comparator -- for certain algorithms, this would enable
// optimizations that rely on the type of the comparator. Additionally, this results in less layers of indirection in
// the call stack when the comparator is invoked, even in an unoptimized build.
template <class _Pred, class _Proj,
    enable_if_t<!is_member_pointer_v<decay_t<_Pred>> && __is_identity_v<decay_t<_Proj>>, int> = 0>
CANN_ASC_STL_API constexpr _Pred& __make_projected(_Pred& __pred, _Proj&)
{
    return __pred;
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_make_projected_h
