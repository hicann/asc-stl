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

#ifndef asc_stl_lib_guard_test_cases_asc_std_variant_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_variant_device_checks_h

#include <asc/std/type_traits>
#include <asc/std/variant>
#include "../../../../support/vocabulary_copy_test.h"

namespace asc_stl_test_variant {

struct sum {
    template <class... T>
    asc_stl_lib_api int operator()(T... value) const
    {
        return (static_cast<int>(value) + ...);
    }
};

struct tracked {
    int* destructions;
    asc_stl_lib_api explicit tracked(int* count) : destructions(count)
    {}
    asc_stl_lib_api ~tracked()
    {
        ++*destructions;
    }
};

template <class T>
using single_variant = asc::std::variant<T>;

struct qualified_visitor {
    asc_stl_lib_api int operator()(int x) & noexcept
    {
        return x;
    }
    asc_stl_lib_api unsigned char operator()(int value) && noexcept
    {
        return static_cast<unsigned char>(value);
    }
    asc_stl_lib_api int operator()(int x, int y) & noexcept
    {
        return x + y;
    }
    asc_stl_lib_api int operator()(const int& x, const int& y, const int& z) && noexcept
    {
        return x + y + z;
    }
};

struct conversion {
    asc_stl_lib_api operator int() & noexcept
    {
        return 7;
    }
    asc_stl_lib_api operator long() && noexcept
    {
        return 17;
    }
};

struct borrowed {
    int& value;
    asc_stl_lib_api explicit borrowed(int& source) noexcept : value(source)
    {}
    asc_stl_lib_api borrowed(const borrowed&) = default;
    asc_stl_lib_api borrowed& operator=(const borrowed& source) noexcept
    {
        value = source.value;
        return *this;
    }
    friend asc_stl_lib_api void swap(borrowed& a, borrowed& b) noexcept
    {
        asc::std::swap(a.value, b.value);
    }
};

struct point {
    int x;
    int y;
    friend asc_stl_lib_api bool operator<=(point a, point b) noexcept
    {
        return a.x <= b.x && a.y <= b.y;
    }
    friend asc_stl_lib_api bool operator>=(point a, point b) noexcept
    {
        return b <= a;
    }
};

struct nullary_visitor {
    int& target;
    asc_stl_lib_api constexpr int& operator()() & noexcept
    {
        return target;
    }
    asc_stl_lib_api constexpr int operator()() && noexcept
    {
        return ++target;
    }
    friend void invoke(nullary_visitor&) = delete;
};

asc_stl_lib_api constexpr bool check_nullary(int seed)
{
    namespace s = asc::std;
    int value = 0;
    nullary_visitor visitor{value};
    static_assert(s::is_same_v<decltype(s::visit(visitor)), int&>);
    static_assert(s::is_same_v<decltype(s::visit<void>(visitor)), void>);
    static_assert(s::is_same_v<decltype(s::visit<long>(visitor)), long>);
    s::visit(visitor) = seed;
    if (&s::visit<const int&>(visitor) != &value || value != seed)
        return false;
    value = 0;
    if (s::visit<long>(nullary_visitor{value}) != 1)
        return false;
    s::visit<void>(nullary_visitor{value});
    return s::visit(nullary_visitor{value}) == 3;
}

static_assert(check_nullary(7));

asc_stl_lib_api bool check_dispatch(int seed)
{
    namespace s = asc::std;
    if (!check_nullary(seed))
        return false;
    const s::variant<int> v(seed + 256);
    qualified_visitor visitor;
    if (s::visit(visitor, v) != seed + 256 || s::visit(visitor, v, v) != 2 * (seed + 256) ||
        s::visit(qualified_visitor{}, v, v, v) != 3 * (seed + 256))
        return false;
    const auto identity = [](const int& value) -> const int& { return value; };
    const auto& ref = s::visit<const int&>(identity, v);
    if (&ref != &s::get<0>(v))
        return false;
    static_assert(!s::is_assignable_v<s::variant<const int>&, int>);
    conversion source;
    s::variant<int, long> a(source), b(conversion{});
    if (a.index() != 0 || b.index() != 1)
        return false;
    b = source;
    if (b.index() != 0)
        return false;
    int left = seed, right = 3;
    s::variant<borrowed> l(s::in_place_index<0>, left), r(s::in_place_index<0>, right);
    l.swap(r);
    const s::variant<point> x(point{1, 2}), y(point{2, 1});
    return left == 3 && right == seed && !(x <= y) && !(x >= y);
}

asc_stl_lib_api int check_variant_assignment(int seed)
{
    using choice = asc::std::variant<int, short>;
    choice left(seed), right(seed - 1);
    if (left == right || !(left != right) || left < right || left <= right || !(left > right && left >= right))
        return 10;
    left = right;
    if (!(left == right && left <= right && left >= right) || left < right || left > right ||
        asc::std::holds_alternative<short>(left) || left.index() == asc::std::variant_npos)
        return 11;
    left = static_cast<short>(seed);
    const auto* assigned = asc::std::get_if<short>(&left);
    if (left.index() != 1 || left.valueless_by_exception() || assigned == nullptr || *assigned != seed)
        return 12;
    return 0;
}

asc_stl_lib_api int check_variant_destruction(int seed)
{
    int destroyed = 0;
    {
        using lifetime = asc::std::variant<int, tracked>;
        lifetime value(asc::std::in_place_index<1>, &destroyed);
        value.emplace<0>(seed);
        if (destroyed != 1 || value.valueless_by_exception())
            return 13;
        value.emplace<1>(&destroyed);
    }
    if (destroyed != 2)
        return 14;
    return 0;
}

template <class FirstType, class SecondType, class NoValueType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_variant_visitors(
    FirstType& first, SecondType& second, NoValueType& no_value)
{
    if (asc::std::get_if<int>(no_value) || asc::std::get_if<1>(&first) || !asc::std::holds_alternative<short>(second) ||
        first.index() != 0 || second.valueless_by_exception() || asc::std::get<0>(first) != 4 ||
        asc::std::get<short>(second) != -2)
        return 1;
    if (asc::std::visit(sum{}, first) != 4 || asc::std::visit(sum{}, first, second) != 2 ||
        asc::std::visit(sum{}, second, first, second) != 0 || asc::std::visit<long>(sum{}, second, first) != 2)
        return 2;
    return 0;
}

asc_stl_lib_api int check_null_variants(int seed)
{
    using nullable = asc::std::variant<asc::std::monostate, int>;
    nullable empty, other_empty, set(seed);
    if (empty.index() != 0 || !(empty == other_empty) || empty == set)
        return 7;
    empty.swap(set);
    if (!(set == other_empty) || empty.index() != 1 || asc::std::get<int>(empty) != seed)
        return 8;
    empty.swap(other_empty);
    return empty == set && asc::std::get<1>(other_empty) == seed ? 0 : 9;
}

asc_stl_lib_api int check(int seed = 7)
{
    if (!check_dispatch(seed))
        return 10;
    using asc::std::swap;
    using choice = asc::std::variant<int, short>;
    static_assert(asc::std::variant_size<choice>::value == 2 && asc::std::variant_size_v<choice> == 2);
    static_assert(asc::std::is_same_v<typename asc::std::variant_alternative<1, choice>::type, short>);
    static_assert(asc::std::is_same_v<asc::std::variant_alternative_t<1, choice>, short>);
    static_assert(asc::std::variant_npos == static_cast<asc::std::size_t>(-1));
    static_assert(asc_stl_copy_test::check_traits<single_variant>());
    using one = asc::std::variant<short>;
    static_assert(asc::std::variant_size<const volatile one>::value == 1 && asc::std::variant_size_v<const one> == 1);
    static_assert(asc::std::is_same_v<typename asc::std::variant_alternative<0, const one>::type, const short>);
    static_assert(asc::std::is_same_v<asc::std::variant_alternative_t<1, volatile choice>, volatile short>);
    if (const int failure = check_variant_assignment(seed))
        return failure;
    if (const int failure = check_variant_destruction(seed))
        return failure;
    choice first(seed - 3), second(asc::std::in_place_index<1>, static_cast<short>(-2));
    choice* no_value = nullptr;
    if (const int failure = check_variant_visitors(first, second, no_value))
        return failure;
    if (!(first < second && first <= second && second > first && second >= first && first != second))
        return 3;
    swap(first, second);
    const auto copy = second;
    if (first.index() != 1 || asc::std::get_if<short>(&first) != &asc::std::get<1>(first) ||
        !asc::std::get_if<int>(&copy) || asc::std::get<int>(copy) != 4 || second != copy ||
        asc::std::hash<choice>{}(second) != asc::std::hash<choice>{}(copy))
        return 4;
    auto& stored = first.emplace<int>(12);
    if (&asc::std::get<0>(first) != &stored || asc::std::visit(sum{}, first) != 12)
        return 5;
    first.emplace<1>(static_cast<short>(3));
    if (asc::std::get<1>(asc::std::move(first)) != 3)  // NOLINT(build/include_what_you_use)
        return 6;
    return check_null_variants(seed);
}

}  // namespace asc_stl_test_variant

#endif  // asc_stl_lib_guard_test_cases_asc_std_variant_device_checks_h
