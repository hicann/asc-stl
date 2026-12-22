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

#ifndef asc_stl_lib_guard_std_detail_functional_mem_fn_h
#define asc_stl_lib_guard_std_detail_functional_mem_fn_h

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
#include <asc/std/__functional/weak_result_type.h>
#include <asc/std/__utility/forward.h>

CANN_ASC_STL_BEGIN_NAMESPACE

template <class T>
class __mem_fn : public __weak_result_type<T> {
public:
    using type = T;

    CANN_ASC_STL_API constexpr explicit __mem_fn(type function) noexcept : function_(function)
    {}

    template <class... Args>
    CANN_ASC_STL_API constexpr invoke_result_t<type, Args...> operator()(Args&&... args) const
    {
        return ::asc::std::__invoke(
            function_, ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
    }

private:
    type function_;
};

template <class R, class T>
CANN_ASC_STL_API constexpr __mem_fn<R T::*> mem_fn(R T::*member) noexcept
{
    return __mem_fn<R T::*>(member);
}

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_functional_mem_fn_h
