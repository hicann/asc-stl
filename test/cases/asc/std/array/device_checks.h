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

#ifndef asc_stl_lib_guard_test_cases_asc_std_array_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_array_device_checks_h

#include <asc/std/array>

namespace asc_stl_test_array {
template <class A>
asc_stl_lib_api constexpr bool endpoints(A& a)
{
    return a.begin() == a.data() && a.end() == a.data() + a.size() && a.cbegin() == a.begin() && a.cend() == a.end() &&
        a.rbegin().base() == a.end() && a.rend().base() == a.begin() && a.crbegin() == a.rbegin() &&
        a.crend() == a.rend();
}

template <class EmptyType, class AlsoEmptyType>
asc_stl_lib_api asc_stl_lib_detail_force_inline constexpr int check_small_arrays(
    EmptyType& empty, AlsoEmptyType& also_empty, int seed)
{
    const auto& const_empty = empty;
    asc::std::array<int, 1> single{{seed}};
    if (single.size() != 1 || single.max_size() != 1 || empty.size() != 0 || single.data() != single.elements ||
        &single[0] != &single.front() || &single.front() != &single.back())
        return 11;
    if (asc::std::get<0>(single) != seed || empty != also_empty)
        return 7;
    empty.fill(4);
    empty.swap(also_empty);
    if (!empty.empty() || empty.max_size() != 0 || !endpoints(empty) || !endpoints(const_empty))
        return 1;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline constexpr int check_array_elements(asc::std::array<int, 3>& a)
{
    const auto& c = a;
    static_assert(asc::std::tuple_size<asc::std::array<int, 3>>::value == 3);
    static_assert(asc::std::is_same_v<typename asc::std::tuple_element<2, asc::std::array<int, 3>>::type, int>);
    static_assert(asc::std::is_same_v<decltype(asc::std::get<0>(static_cast<asc::std::array<int, 3>&&>(a))), int&&>);
    static_assert(
        asc::std::is_same_v<decltype(asc::std::get<0>(static_cast<const asc::std::array<int, 3>&&>(c))), const int&&>);
    int&& moved_element = asc::std::get<1>(static_cast<asc::std::array<int, 3>&&>(a));
    const int&& const_moved_element = asc::std::get<2>(static_cast<const asc::std::array<int, 3>&&>(c));
    if (&moved_element != &a[1] || &const_moved_element != &c[2])
        return 6;
    return 0;
}

template <class AType, class BType, class CType>
asc_stl_lib_api asc_stl_lib_detail_force_inline constexpr int check_array_mutations(AType& a, BType& b, const CType& c)
{
    if (a.empty() || a.max_size() != 3 || !endpoints(a) || !endpoints(c) || c.front() != 4 || c.back() != 2)
        return 2;
    a.back() = a.front();
    if (c[2] != 4 || *(a.rbegin() + 1) != -1 || asc::std::get<1>(c) != -1)
        return 3;
    asc::std::get<1>(a) = 5;
    if (!(a > b && b < a && a >= b && b <= a && a != b && a == a))
        return 4;
    asc::std::swap(a, b);  // NOLINT(build/include_what_you_use)
    b.fill(9);
    return 0;
}

asc_stl_lib_api constexpr int check_array_order_and_copy(int seed)
{
    const asc::std::array<int, 2> low{{3, 6}}, high{{3, 7}};
    if (low == high || !(low < high) || high < low || !(high > low) || low > high || !(low <= low) || high <= low ||
        !(high >= high) || low >= high)
        return 9;
    const int source[] = {seed};
    auto copy = asc::std::to_array(source);
    static_assert(asc::std::is_same_v<decltype(copy), asc::std::array<int, 1>>);
    copy[0] = 0;
    if (copy[0] != 0 || source[0] != seed)
        return 10;
    return 0;
}

asc_stl_lib_api constexpr int check(int seed = 7)
{
    asc::std::array<int, 0> empty{}, also_empty{};
    using one = asc::std::array<int, 1>;
    static_assert(asc::std::is_same_v<one::value_type, int> && asc::std::is_same_v<one::size_type, asc::std::size_t> &&
        asc::std::is_same_v<one::difference_type, asc::std::ptrdiff_t> && asc::std::is_same_v<one::reference, int&> &&
        asc::std::is_same_v<one::const_reference, const int&> && asc::std::is_same_v<one::pointer, int*> &&
        asc::std::is_same_v<one::const_pointer, const int*> && asc::std::is_same_v<one::iterator, int*> &&
        asc::std::is_same_v<one::const_iterator, const int*> &&
        asc::std::is_same_v<one::reverse_iterator, asc::std::reverse_iterator<int*>> &&
        asc::std::is_same_v<one::const_reverse_iterator, asc::std::reverse_iterator<const int*>>);
    if (const int failure = check_small_arrays(empty, also_empty, seed))
        return failure;
    int raw[] = {seed - 3, -1, 2};
    auto a = asc::std::to_array(raw);
    auto b = asc::std::to_array(static_cast<int(&&)[3]>(raw));
    if (const int failure = check_array_elements(a))
        return failure;
    const auto& c = a;
    using zero = decltype(empty);
    static_assert(asc::std::is_same_v<decltype(asc::std::declval<zero&>().front()), int&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::declval<const zero&>().front()), const int&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::declval<zero&>().back()), int&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::declval<const zero&>().back()), const int&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::declval<zero&>()[0]), int&>);
    static_assert(asc::std::is_same_v<decltype(asc::std::declval<const zero&>()[0]), const int&>);
    if (const int failure = check_array_mutations(a, b, c))
        return failure;
    using empty_type = asc::std::array<int, 0>;
    static_assert(asc::std::tuple_size<empty_type>::value == 0);
    static_assert(asc::std::is_same_v<typename asc::std::tuple_element<0, const one>::type, const int>);
    if (!(empty == also_empty) || empty < also_empty || empty > also_empty || !(empty <= also_empty) ||
        !(empty >= also_empty))
        return 8;
    if (const int failure = check_array_order_and_copy(seed))
        return failure;
    return a[1] == -1 && b[0] == 9 && b[1] == 9 && b[2] == 9 ? 0 : 5;
}
}  // namespace asc_stl_test_array

#endif  // asc_stl_lib_guard_test_cases_asc_std_array_device_checks_h
