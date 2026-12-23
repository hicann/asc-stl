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

#ifndef asc_stl_lib_guard_test_cases_asc_std_mdspan_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_mdspan_simd_checks_h

#include <asc/std/mdspan>

namespace asc_stl_test_mdspan {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using ext = s::dextents<int, 2>;
    const ext square(2, 2), flat(1, 4);
    s::layout_left::mapping<ext> left(square), other_left(flat);
    s::layout_right::mapping<ext> right(square), other_right(flat);
    if (left != left || !(left != other_left))
        return 1;
    if (right != right || !(right != other_right))
        return 2;
    const s::array<int, 2> row{{2, 1}}, column{{1, 2}};
    s::layout_stride::mapping<ext> a(square, row), b(square, column), same_layout(square, row);
    if (a != same_layout || !(a != b))
        return 3;
    if (!(a == same_layout) || a == b)
        return 4;
    const auto step = b.strides();
    if (step[0] != 1 || step[1] != 2 || b(1, 1) != 3)
        return 5;
    int storage[] = {seed, 0, 0, -seed};
    s::mdspan<int, ext, s::layout_stride> view(storage, b);
    view(0, 1) = seed + 2;
    return &view(0, 0) == storage && view(1, 1) == -seed && storage[2] == seed + 2 ? 0 : 6;
}
}  // namespace asc_stl_test_mdspan

#endif  // asc_stl_lib_guard_test_cases_asc_std_mdspan_simd_checks_h
