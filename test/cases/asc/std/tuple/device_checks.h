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

#ifndef asc_stl_lib_guard_test_cases_asc_std_tuple_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_tuple_device_checks_h

#include <asc/std/tuple>

namespace asc_stl_test_tuple {

struct item {
    int value;
    int* swaps;
};

asc_stl_lib_api void swap(item& a, item& b) noexcept
{
    ++*a.swaps;
    asc::std::swap(a.value, b.value);
}

struct digits {
    int value;
    asc_stl_lib_api digits(int x, int y) : value(10 * x + y)
    {}
};

asc_stl_lib_api int check_tuple_swap(int seed)
{
    using asc::std::swap;
    namespace s = asc::std;
    int swaps = 0;
    s::tuple<item> a(item{seed, &swaps}), b(item{seed + 1, &swaps});
    a.swap(b);
    if (swaps != 1 || s::get<0>(a).value != seed + 1 || s::get<0>(b).value != seed)
        return 11;
    auto empty = s::tuple_cat();
    s::tuple<> other_empty;
    if (!(empty == other_empty) || empty != other_empty || empty < other_empty || empty > other_empty ||
        !(empty <= other_empty) || !(empty >= other_empty) || s::apply([seed]() { return seed; }, empty) != seed ||
        s::make_from_tuple<int>(empty) != 0)
        return 7;
    empty.swap(other_empty);
    return 0;
}

asc_stl_lib_api int check_tuple_order_and_references(int seed)
{
    namespace s = asc::std;
    using pair = s::tuple<int, short>;
    static_assert(s::is_same_v<typename s::tuple_element<0, const pair>::type, const int> &&
        s::is_same_v<s::tuple_element_t<1, const pair>, const short>);
    static_assert(s::tuple_size_v<const pair> == 2 && s::tuple_size_v<decltype(s::tuple_cat())> == 0);
    int referent = seed;
    const auto captured = s::make_tuple(referent);
    auto forwarded = s::forward_as_tuple(referent, s::move(referent));
    static_assert(s::is_same_v<decltype(forwarded), s::tuple<int&, int&&>>);
    s::get<0>(forwarded) = seed + 1;
    if (s::get<1>(forwarded) != seed + 1 || s::get<0>(captured) != seed)
        return 8;
    pair low(0, 9), high(1, -9);
    if (!(low < high && low <= high && high > low && high >= low) || low == high || !(low != high))
        return 9;
    low.swap(high);
    if (s::get<0>(low) != 1 || s::get<1>(low) != -9 || s::get<0>(high) != 0 || s::get<1>(high) != 9)
        return 10;
    return 0;
}

asc_stl_lib_api int check_tuple_construction(int seed)
{
    using asc::std::swap;
    static_assert(asc::std::tuple_size_v<decltype(asc::std::tuple_cat())> == 0);
    asc::std::tuple<const int, short, int*> defaults;
    if (asc::std::get<0>(defaults) != 0 || asc::std::get<1>(defaults) != 0 || asc::std::get<2>(defaults) != nullptr)
        return 6;
    auto start = asc::std::make_tuple(2, static_cast<short>(seed));
    static_assert(asc::std::is_same_v<asc::std::tuple_element_t<1, decltype(start)>, short>);
    const auto& fixed = start;
    if (asc::std::get<int>(fixed) != 2 || asc::std::get<1>(fixed) != 7 ||
        asc::std::make_from_tuple<digits>(start).value != 27 ||
        asc::std::apply([](int a, int b) { return a - b; }, start) != -5)
        return 1;
    int x = 5, y = 6;
    auto refs = asc::std::forward_as_tuple(x, y);
    asc::std::get<0>(refs) = 11;
    asc::std::tie(asc::std::ignore, y) = start;
    if (x != 11 || y != 7)
        return 2;

    auto joined = asc::std::tuple_cat(asc::std::tuple<>(), start, asc::std::tie(x), asc::std::tuple<>());
    asc::std::get<2>(joined) = -9;
    if (x != -9 || asc::std::get<1>(joined) != 7)
        return 3;
    auto end = asc::std::make_tuple(2, static_cast<short>(8));
    if (!(start < end && start <= end && end > start && end >= start && end != start && end == end))
        return 4;
    swap(start, end);
    if (asc::std::get<1>(start) != 8 ||
        asc::std::get<short>(asc::std::move(end)) != 7)  // NOLINT(build/include_what_you_use)
        return 5;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (const int failure = check_tuple_swap(seed))
        return failure;
    if (const int failure = check_tuple_order_and_references(seed))
        return failure;
    return check_tuple_construction(seed);
}

}  // namespace asc_stl_test_tuple

#endif  // asc_stl_lib_guard_test_cases_asc_std_tuple_device_checks_h
