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

#ifndef asc_stl_lib_guard_test_cases_asc_std_scoped_allocator_simd_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_scoped_allocator_simd_checks_h

#include <asc/std/scoped_allocator>
#include <asc/std/type_traits>

namespace asc_stl_test_scoped_allocator {
template <class T>
struct tiny {
    using value_type = T;
    using size_type = unsigned;
    using pointer = T*;
    using difference_type = __PTRDIFF_TYPE__;
    template <class U>
    struct rebind {
        using other = tiny<U>;
    };
};
}  // namespace asc_stl_test_scoped_allocator
namespace asc_stl_test_scoped_allocator {
CANN_ASC_STL_API int check(int seed)
{
    namespace s = asc::std;
    using adapted = s::scoped_allocator_adaptor<tiny<short>>;
    static_assert(s::is_same_v<adapted::size_type, unsigned>);
    static_assert(s::is_same_v<adapted::value_type, short>);
    const adapted::value_type value = static_cast<short>(-seed);
    const adapted::size_type count = 0;
    return value < 0 && count == 0 ? 0 : 1;
}
}  // namespace asc_stl_test_scoped_allocator

#endif  // asc_stl_lib_guard_test_cases_asc_std_scoped_allocator_simd_checks_h
