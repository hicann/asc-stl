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

#include "../../../support/w09_w10_semantics.h"
#include "../../../support/dlpack_review_regression.h"

constexpr bool check_relaxed_bounds()
{
    using dims = asc::std::extents<unsigned, 2>;
    using layout = asc::layout_stride_relaxed::mapping<dims, asc::steps<1, int>, int>;
    const layout backward(dims{}, asc::steps<1, int>(-1), 1);
    const layout wide(dims{}, asc::steps<1, int>(__INT_MAX__));
    using shifted_dims = asc::std::extents<asc::std::size_t, 3>;
    const asc::layout_stride_relaxed::mapping<shifted_dims> shifted(shifted_dims{}, asc::steps<1>(1), 2);
    using scalar_dims = asc::std::extents<unsigned>;
    const asc::layout_stride_relaxed::mapping<scalar_dims, asc::steps<0, int>, int> scalar(
        scalar_dims{}, asc::steps<0, int>{}, 3);
    using static_dims = asc::std::extents<asc::std::size_t, 2, 3>;
    using dynamic_dims = asc::std::dextents<asc::std::size_t, 2>;
    const asc::layout_stride_relaxed::mapping<static_dims> reversed(static_dims{}, asc::steps<2>(-3, 1), 3);
    const asc::layout_stride_relaxed::mapping<dynamic_dims> converted(reversed);
    return backward(1) == 0 && backward.stride(0) == -1 && backward.required_span_size() == 2 &&
        wide.required_span_size() == static_cast<unsigned>(__INT_MAX__) + 1u && shifted(2) == 4 &&
        shifted.required_span_size() == 5 && scalar() == 3 && scalar.required_span_size() == 4 &&
        converted.offset() == 3 && converted(0, 0) == 3 && converted(1, 0) == 0 && converted.required_span_size() == 6;
}
static_assert(check_relaxed_bounds());

int main()
{
    const int core = asc_stl_w09_w10_test::evaluate_extension_mdspan();
    if (core != 0)
        return core;
#if defined(asc_stl_lib_has_dlpack)
    return asc_stl_dlpack_review::evaluate() ? asc_stl_w09_w10_test::evaluate_dlpack() : 91;
#else
    return 0;
#endif
}
