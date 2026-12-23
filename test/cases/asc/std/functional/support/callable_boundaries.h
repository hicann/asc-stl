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

#ifndef asc_stl_lib_guard_test_cases_asc_std_functional_support_callable_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_functional_support_callable_boundaries_h

#include <asc/std/functional>
#include <asc/std/type_traits>

namespace asc_stl_test_functional {
namespace callable_boundaries {
namespace s = ::asc::std;

struct uncomparable {};

CANN_ASC_STL_API bool arithmetic(int seed)
{
    const int value = 7 + 3 * (seed & 3);
    const unsigned full = ~0u;
    const unsigned short one = 1;
    static_assert(!s::is_invocable_v<s::modulus<>, double, int>);
    if (s::modulus<int>{}(-value, -3) != -1 || s::modulus<>{}(value, -3L) != 1 || s::modulus<>{}(0, -3) != 0)
        return false;
    if (s::multiplies<unsigned>{}(full, 2u) != full - 1 || s::multiplies<>{}(0u, full) != 0u)
        return false;
    static_assert(s::is_same_v<decltype(s::negate<>{}(one)), int>);
    if (s::negate<unsigned>{}(1u) != full || s::negate<>{}(one) != -1 || s::negate<>{}(0) != 0)
        return false;
    static_assert(!s::is_invocable_v<s::not_equal_to<>, uncomparable, int>);
    if (s::not_equal_to<int>{}(0, 0) || !s::not_equal_to<>{}(one, 0L))
        return false;
    static_assert(s::is_same_v<decltype(s::plus<>{}(one, one)), int>);
    return s::plus<unsigned>{}(full, 1u) == 0u && s::plus<>{}(one, -1) == 0;
}

template <class Op>
CANN_ASC_STL_API bool comparison(Op op, bool smaller, bool same, bool larger)
{
    static_assert(!s::is_invocable_v<Op, uncomparable, int>);
    return op(short{-1}, 0L) == smaller && op(short{0}, 0L) == same && op(short{1}, 0L) == larger;
}

struct above_limit {
    int limit;
    int calls = 0;
    CANN_ASC_STL_API bool operator()(int value)
    {
        ++calls;
        return value > limit;
    }
};

CANN_ASC_STL_API bool references(int seed)
{
    using wrapper = s::reference_wrapper<int>;
    static_assert(!s::is_default_constructible_v<wrapper> && !s::is_constructible_v<wrapper, int&&>);
    int first = seed, second = 0;
    wrapper copy = s::ref(first);
    const wrapper original = s::ref(copy);
    copy = s::ref(second);
    copy.get() = -1;
    if (&original.get() != &first || first != seed || &copy.get() != &second || second != -1)
        return false;
    above_limit predicate{seed};
    const s::reference_wrapper<above_limit> wrapped(predicate);
    const auto negated = s::not_fn(wrapped);
    if (!negated(seed) || negated(seed + 1) || predicate.calls != 2)
        return false;
    if (wrapped(seed - 1) || !wrapped(seed + 1) || predicate.calls != 4)
        return false;

    using array = const int[3];
    using function = int(short);
    static_assert(s::is_same_v<typename s::unwrap_reference<const wrapper>::type, const wrapper>);
    static_assert(s::is_same_v<typename s::unwrap_reference<wrapper>::type, int&>);
    static_assert(s::is_same_v<s::unwrap_reference_t<array>, array>);
    static_assert(s::is_same_v<s::unwrap_reference_t<s::reference_wrapper<const int>>, const int&>);
    static_assert(s::is_same_v<typename s::unwrap_ref_decay<const wrapper&>::type, int&>);
    static_assert(s::is_same_v<s::unwrap_ref_decay_t<array&>, const int*>);
    static_assert(s::is_same_v<s::unwrap_ref_decay_t<function&>, function*>);
    return true;
}
}  // namespace callable_boundaries

CANN_ASC_STL_API int check_callable_boundaries(int seed)
{
    namespace s = ::asc::std;
    using callable_boundaries::comparison;
    if (!callable_boundaries::arithmetic(seed))
        return 1;
    if (!comparison(s::ranges::equal_to{}, false, true, false) ||
        !comparison(s::ranges::not_equal_to{}, true, false, true))
        return 2;
    if (!comparison(s::ranges::greater{}, false, false, true) ||
        !comparison(s::ranges::greater_equal{}, false, true, true))
        return 3;
    if (!comparison(s::ranges::less{}, true, false, false) || !comparison(s::ranges::less_equal{}, true, true, false))
        return 4;
    if (!callable_boundaries::references(seed))
        return 5;
    return 0;
}
}  // namespace asc_stl_test_functional

#endif  // asc_stl_lib_guard_test_cases_asc_std_functional_support_callable_boundaries_h
