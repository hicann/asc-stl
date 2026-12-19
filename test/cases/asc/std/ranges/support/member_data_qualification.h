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

#pragma once

#include <asc/std/ranges>
#include <asc/std/type_traits>

namespace asc_stl_test_ranges {
struct borrowed_data {
    int* member;
    int* first;
    CANN_ASC_STL_API constexpr int* begin() const
    {
        return first;
    }
    CANN_ASC_STL_API constexpr int* end() const
    {
        return first + 1;
    }
    CANN_ASC_STL_API constexpr int*& data() &
    {
        return member;
    }
    CANN_ASC_STL_API constexpr int* const& data() const&
    {
        return member;
    }
    int* data() && = delete;
    int* data() const&& = delete;
};
struct only_rvalue_data {
    CANN_ASC_STL_API int* data() &&;
};
}  // namespace asc_stl_test_ranges

namespace asc::std::ranges {
template <>
inline constexpr bool enable_borrowed_range<::asc_stl_test_ranges::borrowed_data> = true;
template <>
inline constexpr bool enable_borrowed_range<::asc_stl_test_ranges::only_rvalue_data> = true;
}  // namespace asc::std::ranges

namespace asc_stl_test_ranges {
CANN_ASC_STL_API constexpr bool qualified_member_data(int seed)
{
    namespace s = ::asc::std;
    namespace r = s::ranges;
    static_assert(!s::is_invocable_v<decltype(r::data), only_rvalue_data>);
    static_assert(!s::is_invocable_v<decltype(r::cdata), only_rvalue_data>);
    int values[] = {seed, seed + 1};
    borrowed_data v{values + 1, values};
    static_assert(s::is_same_v<decltype(r::data(v)), int*>);
    return r::data(v) == values + 1 && r::data(static_cast<borrowed_data&&>(v)) == values + 1 &&
        r::cdata(v) == values + 1 && r::cdata(static_cast<borrowed_data&&>(v)) == values + 1;
}
}  // namespace asc_stl_test_ranges
