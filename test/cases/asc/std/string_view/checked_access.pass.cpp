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

#include <asc/std/string_view>
#include <type_traits>
#include <utility>
#include "../../../../support/checked_access.h"

namespace {
using asc_stl_test::throws_out_of_range;
using view = asc::std::string_view;
using size_type = view::size_type;

static_assert(std::is_same_v<decltype(std::declval<const view&>().at(0)), const char&>);
static_assert(std::is_same_v<decltype(std::declval<const view&>().copy(nullptr, 0)), size_type>);
static_assert(std::is_same_v<decltype(std::declval<const view&>().substr()), view>);
static_assert(!noexcept(view{}.at(0)) && !noexcept(view{}.copy(nullptr, 0)) && !noexcept(view{}.substr()));
static_assert(noexcept(view{}.compare(view{})) && !noexcept(view{}.compare(0, 0, view{})));

template <class... Args>
using compare_type = int (view::*)(size_type, size_type, Args...) const;

template <class... Args>
constexpr bool has_compare()
{
    using signature = compare_type<Args...>;
    return std::is_same_v<decltype(static_cast<signature>(&view::compare)), signature>;
}
static_assert(has_compare<view>() && has_compare<view, size_type, size_type>());
static_assert(has_compare<const char*>() && has_compare<const char*, size_type>());

constexpr bool checked_slices()
{
    const view text("a\0bc", 4);
    const view empty;
    char output[] = {'!', '!', '!', '!'};
    return &text.at(1) == text.data() + 1 && text.substr().data() == text.data() &&
        text.substr(2, view::npos) == "bc" && text.substr(text.size()).empty() &&
        text.substr(text.size()).data() == text.end() && empty.substr().data() == nullptr &&
        text.copy(output + 1, view::npos, 2) == 2 && output[0] == '!' && output[1] == 'b' && output[2] == 'c' &&
        output[3] == '!' && text.copy(output, 2, text.size()) == 0 && empty.copy(output, 1) == 0 && output[0] == '!';
}
static_assert(checked_slices());

constexpr bool checked_compare()
{
    const view text("a\0bc", 4);
    const view other("xybc");
    return text.compare(2, view::npos, view("bc")) == 0 && text.compare(2, 1, other, 2, view::npos) < 0 &&
        text.compare(text.size(), 0, other, other.size(), 1) == 0 && text.compare(0, 3, "a\0b") > 0 &&
        text.compare(0, 3, "a\0b", 3) == 0 && text.compare(text.size(), 1, "") == 0;
}
static_assert(checked_compare());

struct tracking_traits : asc::std::char_traits<char> {
    inline static unsigned copies = 0;
    inline static const char* source = nullptr;

    static char* copy(char* dest, const char* from, size_type count)  // NOLINT(build/include_what_you_use)
    {
        ++copies;
        source = from;
        return asc::std::char_traits<char>::copy(dest, from, count);
    }

    static int compare(const char* first, const char* second, size_type count)
    {
        return asc::std::char_traits<char>::compare(second, first, count);
    }
};

bool uses_traits()
{
    using custom_view = asc::std::basic_string_view<char, tracking_traits>;
    const custom_view text("abc");
    char output[] = {'!', '!'};
    if (text.copy(output, 1) != 1 || output[0] != 'a' || output[1] != '!' || tracking_traits::copies != 1)
        return false;
    if (text.copy(output, 2, text.size()) != 0 || tracking_traits::copies != 2 ||
        tracking_traits::source != text.end() || output[0] != 'a')
        return false;
    return custom_view{}.copy(output, 1) == 0 && tracking_traits::copies == 3 && tracking_traits::source == nullptr &&
        text.compare(1, 1, custom_view("c")) > 0 && text.compare(1, 1, custom_view("xc"), 1, 1) > 0 &&
        text.compare(1, 1, "c") > 0 && text.compare(1, 1, "cx", 1) > 0;
}

bool compare_rejects_invalid_positions(view text)
{
    const auto past = text.size() + 1;
    return throws_out_of_range([&] { (void)text.compare(past, 0, text); }) &&
        throws_out_of_range([&] { (void)text.compare(past, 1, text, 0, 1); }) &&
        throws_out_of_range([&] { (void)text.compare(0, 1, text, past, 0); }) &&
        throws_out_of_range([&] { (void)text.compare(past, 0, ""); }) &&
        throws_out_of_range([&] { (void)text.compare(past, 0, "", 0); });
}
}  // namespace

int main()
{
    if (!checked_slices() || !checked_compare() || !uses_traits())
        return 1;
    const view text("abc");
    if (!throws_out_of_range([&] { (void)text.at(text.size()); }) || !throws_out_of_range([] { (void)view{}.at(0); }) ||
        !throws_out_of_range([&] { (void)text.substr(view::npos, 0); }))
        return 2;
    char output[] = {'!', '!'};
    if (!throws_out_of_range([&] { (void)text.copy(output, 1, text.size() + 1); }) ||
        !throws_out_of_range([&] { (void)text.copy(output, 0, view::npos); }) || output[0] != '!' || output[1] != '!')
        return 3;
    return compare_rejects_invalid_positions(text) && text == "abc" ? 0 : 4;
}
