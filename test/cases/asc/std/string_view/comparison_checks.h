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

#ifndef asc_stl_lib_guard_test_cases_asc_std_string_view_comparison_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_string_view_comparison_checks_h

#include <asc/std/string_view>

namespace asc_stl_test_string_view {
template <class View>
asc_stl_lib_api bool compare_views(View lo, View hi)
{
    auto p = lo.data();
    auto q = hi.data();
    return lo < hi && lo <= q && p < hi && hi > lo && hi >= p && q > lo && lo != hi && lo == p && p == lo && lo != q &&
        q != lo && p <= lo && q >= lo && hi > p && lo < q && p <= hi && !(q > hi);
}
asc_stl_lib_api int check_literal_views()
{
    namespace s = asc::std;
    using asc::std::literals::string_view_literals::operator""sv;
    if (!compare_views("a"sv, "b"sv) || !compare_views(u"a"sv, u"b"sv) || !compare_views(U"a"sv, U"b"sv) ||
        !compare_views(L"a"sv, L"b"sv))
        return 1;
#if asc_stl_lib_detail_has_char8_t()
    if (!compare_views(u8"a"sv, u8"b"sv))
        return 2;
#endif
    const s::u32string_view u32 = U"A\0Z"sv;
    if (u32.size() != 3 || u32[1] != 0 || u32.back() != U'Z' || u32 == U"A"sv)
        return 6;
    const s::wstring_view wide = L"\0Z"sv;
    if (wide.size() != 2 || wide.front() != 0 || wide[1] != L'Z' || wide.empty())
        return 7;
#if asc_stl_lib_detail_has_char8_t()
    const s::u8string_view u8view = u8"A\0Z"sv;
    if (u8view.size() != 3 || u8view[1] != 0 || u8view.back() != u8'Z' || u8view == u8"A"sv)
        return 8;
#endif
    return 0;
}

asc_stl_lib_api int check_character_traits(int seed)
{
    namespace s = asc::std;
    const char a[] = {static_cast<char>(seed + 90), 0, 'x', 0};
    const char b[] = {'a', 0, 'x', 0};
    const s::string_view lhs(a, 3), rhs(b, 3);
    using traits = s::string_view::traits_type;
    if (traits::length(a) != 1 || traits::compare(a, b, 3) != 0 || !traits::eq(a[1], char{}))
        return 5;
    return lhs == rhs && s::hash<s::string_view>{}(lhs) == s::hash<s::string_view>{}(rhs) &&
            lhs.compare(s::string_view(b, 1)) > 0 && s::string_view(b, 1).compare(rhs) < 0 ?
        0 :
        3;
}

asc_stl_lib_api int check_comparison(int seed)
{
    using asc::std::literals::string_view_literals::operator""sv;
    if (const int failure = check_literal_views())
        return failure;
    const auto short_text = "a"sv;
    const auto with_zero = "a\0"sv;
    const auto wide_zero = u"\0x"sv;
    if (with_zero.size() != 2 || short_text == with_zero || !(short_text != with_zero) || !(short_text < with_zero) ||
        with_zero <= short_text || !(with_zero > short_text) || short_text >= with_zero || !(with_zero <= with_zero) ||
        !(with_zero >= with_zero) || wide_zero.size() != 2 || wide_zero[0] != 0 || wide_zero[1] != u'x' ||
        !(""sv < short_text))
        return 4;
    return check_character_traits(seed);
}
}  // namespace asc_stl_test_string_view

#endif  // asc_stl_lib_guard_test_cases_asc_std_string_view_comparison_checks_h
