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

#ifndef asc_stl_lib_guard_std_detail_algorithm_in_out_out_result_h
#define asc_stl_lib_guard_std_detail_algorithm_in_out_out_result_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/convertible_to.h>
#include <asc/std/__utility/move.h>

CANN_ASC_STL_BEGIN_NAMESPACE

namespace ranges {
template <class Input, class Output1, class Output2>
struct in_out_out_result {
    CANN_ASC_STL_NO_UNIQUE_ADDRESS Input in;
    CANN_ASC_STL_NO_UNIQUE_ADDRESS Output1 out1;
    CANN_ASC_STL_NO_UNIQUE_ADDRESS Output2 out2;

    CANN_ASC_STL_DETAIL_TEMPLATE(class OtherInput, class OtherOutput1, class OtherOutput2)
    CANN_ASC_STL_DETAIL_REQUIRES(convertible_to<Input const&, OtherInput>&&
            convertible_to<Output1 const&, OtherOutput1>&& convertible_to<Output2 const&, OtherOutput2>)
    CANN_ASC_STL_API constexpr operator in_out_out_result<OtherInput, OtherOutput1, OtherOutput2>() const&
    {
        return {in, out1, out2};
    }

    CANN_ASC_STL_DETAIL_TEMPLATE(class OtherInput, class OtherOutput1, class OtherOutput2)
    CANN_ASC_STL_DETAIL_REQUIRES(convertible_to<Input, OtherInput>&& convertible_to<Output1, OtherOutput1>&&
            convertible_to<Output2, OtherOutput2>)
    CANN_ASC_STL_API constexpr operator in_out_out_result<OtherInput, OtherOutput1, OtherOutput2>() &&
    {
        return {::asc::std::move(in), ::asc::std::move(out1),
            ::asc::std::move(out2)};  // NOLINT(build/include_what_you_use)
    }
};

}  // namespace ranges

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_algorithm_in_out_out_result_h
