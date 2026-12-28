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

#include <asc/std/functional>
#include <asc/std/bit>

#include "support/callable_boundaries.h"

namespace asc_stl_test_functional {
template <class T, class = void>
struct has_transparency : asc::std::false_type {};
template <class T>
struct has_transparency<T, asc::std::void_t<typename T::is_transparent>>
    : asc::std::is_same<typename T::is_transparent, void> {};

template <class T>
asc_stl_lib_api constexpr bool check_operators(int a, int b)
{
    return asc::std::plus<T>{}(a, b) == (a + b) && asc::std::minus<T>{}(a, b) == (a - b) &&
        asc::std::multiplies<T>{}(a, b) == (a * b) && asc::std::divides<T>{}(a, b) == (a / b) &&
        asc::std::modulus<T>{}(a, b) == (a % b) && asc::std::bit_and<T>{}(a, b) == (a & b) &&
        asc::std::bit_or<T>{}(a, b) == (a | b) && asc::std::bit_xor<T>{}(a, b) == (a ^ b) &&
        asc::std::equal_to<T>{}(a, b) == (a == b) && asc::std::not_equal_to<T>{}(a, b) == (a != b) &&
        asc::std::less<T>{}(a, b) == (a < b) && asc::std::greater<T>{}(a, b) == (a > b) &&
        asc::std::less_equal<T>{}(a, b) == (a <= b) && asc::std::greater_equal<T>{}(a, b) == (a >= b) &&
        asc::std::logical_and<T>{}(a, b) == (a && b) && asc::std::logical_or<T>{}(a, b) == (a || b) &&
        asc::std::negate<T>{}(a) == -a && asc::std::bit_not<T>{}(a) == ~a && asc::std::logical_not<T>{}(a) == !a;
}

struct add_into {
    asc_stl_lib_api int operator()(int& target, int value) const
    {
        target += value;
        return target;
    }
};

asc_stl_lib_api int call_adapters(int seed)
{
    namespace s = ::asc::std;
    static_assert(!s::is_constructible_v<s::reference_wrapper<int>, int>);
    static_assert(!s::is_constructible_v<s::reference_wrapper<int>, add_into&>);
    static_assert(s::is_constructible_v<s::reference_wrapper<int>, int&>);
    add_into add;
    int value = seed;
    s::reference_wrapper<int> ref(value);
    const s::reference_wrapper<add_into> callable(add);
    if (s::invoke(callable, ref, 2) != seed + 2 || value != seed + 2 || callable(value, -2) != seed)
        return 1;
    const short narrowed = s::invoke_r<short>(add, ref, 3);
    if (narrowed != seed + 3 || value != seed + 3)
        return 2;
    auto add_bound = s::bind(add, ref, s::placeholders::_1);
    auto add_front = s::bind_front(add, ref);
    if (add_bound(-3) != seed || add_front(-1) != seed - 1 || value != seed - 1)
        return 3;
    if (!s::ranges::equal_to{}(value, seed - 1) || !s::ranges::not_equal_to{}(value, seed) ||
        !s::ranges::less{}(value, seed) || !s::ranges::greater{}(seed, value) ||
        !s::ranges::less_equal{}(value, value) || !s::ranges::greater_equal{}(seed, value))
        return 4;
    return 0;
}

asc_stl_lib_api int bind_and_mask_boundaries(int seed)
{
    namespace s = ::asc::std;
    const auto reversed = s::bind<long>(s::minus<int>{}, s::placeholders::_2, s::placeholders::_1);
    static_assert(s::is_same_v<decltype(reversed(1, 2)), long>);
    if (reversed(seed, 0) != -seed || reversed(seed, seed) != 0)
        return 1;
    const auto unbound = s::bind_front(s::minus<int>{});
    const auto fully_bound = s::bind_front(s::minus<int>{}, seed, seed + 1);
    static_assert(!s::is_invocable_v<decltype(fully_bound), int>);
    if (unbound(0, seed) != -seed || fully_bound() != -1)
        return 2;

    const auto high = 1u << (sizeof(unsigned) * __CHAR_BIT__ - 1);
    const unsigned full = ~0u;
    const unsigned char low = 1;
    static_assert(s::is_same_v<decltype(s::bit_not<>{}(low)), int>);
    static_assert(!s::is_invocable_v<s::bit_not<>, double>);
    static_assert(!s::is_invocable_v<s::bit_and<>, double, unsigned>);
    if (s::bit_and<unsigned>{}(full, high) != high || s::bit_and<>{}(high, low) != 0)
        return 3;
    if (s::bit_not<unsigned>{}(0u) != full || s::bit_not<unsigned>{}(full) != 0 || s::bit_not<>{}(low) != -2 ||
        s::bit_not<>{}(high) != full - high)
        return 4;
    return 0;
}

struct member_value {
    int current;
    asc_stl_lib_api constexpr int add(int delta)
    {
        return current += delta;
    }
};

asc_stl_lib_api int check_bitwise_operators()
{
    namespace s = ::asc::std;
    const unsigned high = 1u << (sizeof(unsigned) * __CHAR_BIT__ - 1);
    const unsigned rest = high - 1;
    if (s::bit_or<unsigned>{}(high, rest) != ~0u || s::bit_or<>{}(high, 0u) != high)
        return 1;
    if (s::bit_xor<unsigned>{}(high, high) != 0 || s::bit_xor<>{}(high, rest) != ~0u)
        return 2;
    return 0;
}

asc_stl_lib_api int check_comparison_operators(int seed, int zero)
{
    namespace s = ::asc::std;
    if (s::divides<int>{}(-seed, 2) != -3 || s::divides<>{}(zero, -seed) != 0)
        return 3;
    if (!s::equal_to<int>{}(zero, 0) || s::equal_to<>{}(-seed, seed))
        return 4;
    if (s::greater<int>{}(seed, seed) || !s::greater<>{}(zero, -seed))
        return 5;
    if (!s::greater_equal<int>{}(zero, zero) || s::greater_equal<>{}(-seed, zero))
        return 6;
    if (s::less<int>{}(zero, zero) || !s::less<>{}(-seed, zero))
        return 7;
    if (!s::less_equal<int>{}(-seed, -seed) || s::less_equal<>{}(zero, -seed))
        return 8;
    return 0;
}

asc_stl_lib_api int check_member_invocation(int seed)
{
    namespace s = ::asc::std;
    member_value value{-seed};
    if (&s::invoke(&member_value::current, &value) != &value.current)
        return 16;
    s::invoke_r<void>(&member_value::add, value, seed);
    if (value.current != 0)
        return 17;
    const auto member = s::mem_fn(&member_value::current);
    member(&value) = -seed;
    if (&member(value) != &value.current || member(value) != -seed)
        return 18;
    const auto bound = s::bind(s::minus<int>{}, s::placeholders::_1, seed);
    static_assert(s::is_bind_expression<decltype(bound)&>::value && !s::is_bind_expression<int>::value);
    static_assert(s::is_bind_expression_v<decltype(bound)> && !s::is_bind_expression_v<decltype(member)>);
    return 0;
}

asc_stl_lib_api int operator_boundaries(int seed)
{
    namespace s = ::asc::std;
    if (const int failure = check_bitwise_operators())
        return failure;
    const int zero = seed - 7;
    if (const int failure = check_comparison_operators(seed, zero))
        return failure;
    if (s::logical_and<int>{}(-seed, zero) || !s::logical_and<>{}(-seed, seed))
        return 9;
    if (!s::logical_not<int>{}(zero) || s::logical_not<>{}(-seed))
        return 10;
    if (s::logical_or<int>{}(zero, zero) || !s::logical_or<>{}(zero, -seed))
        return 11;
    if (s::minus<int>{}(-seed, -seed) != 0 || s::minus<>{}(zero, -seed) != seed)
        return 12;

    int values[] = {-seed, zero};
    const s::default_searcher<int*> empty(values + 1, values + 1);
    const auto at_start = empty(values, values + 2);
    const auto at_end = empty(values + 2, values + 2);
    if (at_start.first != values || at_start.second != values || at_end.first != values + 2 ||
        at_end.second != values + 2)
        return 13;
    const int& read_only = values[0];
    const auto reference = s::cref(read_only);
    values[0] += 1;
    if (&reference.get() != values || reference.get() != 1 - seed)
        return 14;
    if (&s::identity{}(read_only) != values || &s::identity{}(values[1]) != values + 1)
        return 15;
    return check_member_invocation(seed);
}

template <class Placeholder>
asc_stl_lib_api int selected_argument(Placeholder position, int last)
{
    auto select = asc::std::bind(asc::std::identity{}, position);
    return select(1, -2, 3, -4, 5, -6, 7, -8, 9, last);
}

struct stateful_predicate {
    bool answer;
    asc_stl_lib_api stateful_predicate() noexcept : answer(false)
    {}
    asc_stl_lib_api stateful_predicate(stateful_predicate&) = default;
    asc_stl_lib_api stateful_predicate(const stateful_predicate&) = default;
    asc_stl_lib_api stateful_predicate(stateful_predicate&&) = default;
    template <class T>
    asc_stl_lib_api explicit stateful_predicate(T&&) noexcept : answer(true)
    {}
    asc_stl_lib_api bool operator()() const noexcept
    {
        return answer;
    }
};

struct callable_with_throwing_copy {
    asc_stl_lib_api callable_with_throwing_copy() = default;
    asc_stl_lib_api callable_with_throwing_copy(const callable_with_throwing_copy&) noexcept(false)
    {}
    asc_stl_lib_api int operator()() const noexcept
    {
        return 1;
    }
};

asc_stl_lib_api void check_callable_traits()
{
    namespace s = asc::std;
    static_assert(has_transparency<s::bit_and<>>::value && !has_transparency<s::bit_and<int>>::value);
    static_assert(has_transparency<s::bit_not<>>::value && !has_transparency<s::bit_not<int>>::value);
    static_assert(has_transparency<s::bit_or<>>::value && !has_transparency<s::bit_or<int>>::value);
    static_assert(has_transparency<s::bit_xor<>>::value && !has_transparency<s::bit_xor<int>>::value);
    static_assert(has_transparency<s::divides<>>::value && !has_transparency<s::divides<int>>::value);
    static_assert(has_transparency<s::equal_to<>>::value && !has_transparency<s::equal_to<int>>::value);
    static_assert(has_transparency<s::greater<>>::value && !has_transparency<s::greater<int>>::value);
    static_assert(has_transparency<s::greater_equal<>>::value && !has_transparency<s::greater_equal<int>>::value);
    static_assert(has_transparency<s::less<>>::value && !has_transparency<s::less<int>>::value);
    static_assert(has_transparency<s::less_equal<>>::value && !has_transparency<s::less_equal<int>>::value);
    static_assert(has_transparency<s::logical_and<>>::value && !has_transparency<s::logical_and<int>>::value);
    static_assert(has_transparency<s::logical_not<>>::value && !has_transparency<s::logical_not<int>>::value);
    static_assert(has_transparency<s::logical_or<>>::value && !has_transparency<s::logical_or<int>>::value);
    static_assert(has_transparency<s::minus<>>::value && !has_transparency<s::minus<int>>::value);
    static_assert(has_transparency<s::modulus<>>::value && !has_transparency<s::modulus<int>>::value);
    static_assert(has_transparency<s::multiplies<>>::value && !has_transparency<s::multiplies<int>>::value);
    static_assert(has_transparency<s::negate<>>::value && !has_transparency<s::negate<int>>::value);
    static_assert(has_transparency<s::not_equal_to<>>::value && !has_transparency<s::not_equal_to<int>>::value);
    static_assert(has_transparency<s::plus<>>::value && !has_transparency<s::plus<int>>::value);
    static_assert(has_transparency<s::identity>::value && !has_transparency<int>::value);
    static_assert(has_transparency<s::ranges::equal_to>::value && !has_transparency<s::equal_to<int>>::value);
    static_assert(has_transparency<s::ranges::greater>::value && !has_transparency<s::greater<int>>::value);
    static_assert(has_transparency<s::ranges::greater_equal>::value && !has_transparency<s::greater_equal<int>>::value);
    static_assert(has_transparency<s::ranges::less>::value && !has_transparency<s::less<int>>::value);
    static_assert(has_transparency<s::ranges::less_equal>::value && !has_transparency<s::less_equal<int>>::value);
    static_assert(has_transparency<s::ranges::not_equal_to>::value && !has_transparency<s::not_equal_to<int>>::value);
    static_assert(s::is_placeholder<decltype(s::placeholders::_3)&>::value == 3 && s::is_placeholder<int>::value == 0);
    static_assert(s::is_placeholder_v<decltype(s::placeholders::_10)> == 10 && s::is_placeholder_v<const int&> == 0);
    static_assert(s::is_same_v<s::reference_wrapper<const int>::type, const int> &&
        s::is_same_v<s::reference_wrapper<int>::type, int>);
}

asc_stl_lib_api int check_placeholder_selection(int seed)
{
    namespace s = asc::std;
    if (selected_argument(s::placeholders::_3, -seed) != 3)
        return 73;
    if (selected_argument(s::placeholders::_4, -seed) != -4)
        return 74;
    if (selected_argument(s::placeholders::_5, -seed) != 5)
        return 75;
    if (selected_argument(s::placeholders::_6, -seed) != -6)
        return 76;
    if (selected_argument(s::placeholders::_7, -seed) != 7)
        return 77;
    if (selected_argument(s::placeholders::_8, -seed) != -8)
        return 78;
    if (selected_argument(s::placeholders::_9, -seed) != 9)
        return 79;
    if (selected_argument(s::placeholders::_10, -seed) != -seed)
        return 80;
    return 0;
}

asc_stl_lib_api int check_hash_and_operators(int seed)
{
    const auto sign = static_cast<__UINT64_TYPE__>(seed & 1) << 63;
    if (asc::std::hash<double>{}(asc::std::bit_cast<double>(sign)) != asc::std::hash<double>{}(0.0))
        return 4;
#if asc_stl_lib_detail_device_compilation() && __SIZEOF_LONG_DOUBLE__ == 8 && __LDBL_MANT_DIG__ == 53
    const long double negative_zero = asc::std::bit_cast<long double>(sign);
    const long double positive_zero = asc::std::bit_cast<long double>(static_cast<__UINT64_TYPE__>(0));
    if (asc::std::hash<long double>{}(negative_zero) != asc::std::hash<long double>{}(positive_zero))
        return 5;
#endif
    for (int a = -3; a <= 3; ++a) {
        for (int b = 1; b <= 4; ++b) {
            if (!check_operators<int>(a, b) || !check_operators<void>(a, b))
                return 1;
        }
    }
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    namespace s = asc::std;
    callable_with_throwing_copy source;
    static_assert(!noexcept(s::bind_front(source)) && !noexcept(s::bind_front(s::move(source))));
    auto original = s::not_fn(stateful_predicate{});
    const auto& constant = original;
    auto copied = original;
    decltype(original) direct(original);
    decltype(original) from_const(constant);
    if (!original() || !copied() || !direct() || !from_const())
        return 81;
    if (&s::invoke_r<const int&>(s::identity{}, seed) != &seed)
        return 82;
    check_callable_traits();
    if (const int failure = check_placeholder_selection(seed))
        return failure;
    if (int status = operator_boundaries(seed))
        return 30 + status;
    if (int status = check_callable_boundaries(seed))
        return 50 + status;
    if (int status = bind_and_mask_boundaries(seed))
        return 20 + status;
    if (int status = call_adapters(seed))
        return 10 + status;
    // Equal signed zeros must remain interchangeable as hash keys.
    if (const int failure = check_hash_and_operators(seed))
        return failure;
    int data[] = {1, 2, 1, 2, 3};
    asc::std::default_searcher search(data + 2, data + 5);
    const auto match = search(data, data + 5);
    const auto absent = search(data, data + 2);
    if (match.first != data + 2 || match.second != data + 5 || absent.first != data + 2 || absent.second != data + 2)
        return 2;
    int& id = asc::std::identity{}(data[0]);
    asc::std::ref(id).get() = 7;
    return &asc::std::cref(id).get() != data || data[0] != 7;
}

}  // namespace asc_stl_test_functional
