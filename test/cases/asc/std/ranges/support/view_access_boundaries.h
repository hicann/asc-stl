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

#ifndef asc_stl_lib_guard_test_cases_asc_std_ranges_support_view_access_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_ranges_support_view_access_boundaries_h

#include <asc/std/array>
#include <asc/std/ranges>
#include <asc/std/type_traits>
#include <asc/std/utility>

namespace asc_stl_test_ranges {
namespace view_access {

struct below {
    int limit = 0;
    asc_stl_lib_api bool operator()(int value) const noexcept
    {
        return value < limit;
    }
};

template <class InputType, class ValuesType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_while_access(InputType& input, ValuesType& values, int seed)
{
    namespace r = ::asc::std::ranges;
    namespace s = ::asc::std;
    using base = r::subrange<int*, int*>;
    using empty = r::empty_view<int>;
    r::drop_while_view<empty, below> default_while;
    r::drop_while_view<base, below> none(input, below{seed - 1}), all(input, below{seed + 2});
    if (default_while.begin() != default_while.end() || none.begin() != values || all.begin() != values + 3)
        return 2;
    const auto& cw = none;
    if (cw.pred()(seed - 1) || !all.pred()(seed + 1) || cw.base().begin() != values ||
        s::move(none).base().end() != values + 3)
        return 3;
    return 0;
}

template <class InputType, class ValuesType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_filter_access(InputType& input, ValuesType& values, int seed)
{
    namespace r = ::asc::std::ranges;
    namespace s = ::asc::std;
    using base = r::subrange<int*, int*>;
    using empty = r::empty_view<int>;
    r::filter_view<empty, below> default_filter;
    r::filter_view<base, below> reject(input, below{seed - 1}), accept(input, below{seed + 2});
    if (default_filter.begin() != default_filter.end() || reject.begin() != reject.end() || *accept.begin() != seed - 1)
        return 4;
    const auto& cf = reject;
    if (cf.pred()(seed - 1) || !accept.pred()(seed + 1) || cf.base().begin() != values ||
        s::move(reject).base().end() != values + 3)
        return 5;
    return 0;
}

asc_stl_lib_api int adapted(int seed)
{
    namespace r = ::asc::std::ranges;
    namespace s = ::asc::std;
    int values[] = {seed - 1, seed, seed + 1};
    using base = r::subrange<int*, int*>;
    base input(values, values + 3);
    using empty = r::empty_view<int>;
    r::drop_view<empty> default_drop;
    r::drop_view<base> dropped(input, 4);
    const auto& cd = dropped;
    if (!default_drop.base().empty() || dropped.begin() != values + 3 || cd.base().begin() != values ||
        s::move(dropped).base().end() != values + 3)
        return 1;
    if (const int failure = check_while_access(input, values, seed))
        return failure;
    if (const int failure = check_filter_access(input, values, seed))
        return failure;
    r::reverse_view<empty> default_reverse;
    r::reverse_view<base> reversed(input);
    const auto& cr = reversed;
    if (default_reverse.begin() != default_reverse.end() || default_reverse.size() != 0 ||
        reversed.begin().base() != values + 3 || cr.begin()[2] != seed - 1 || reversed.end().base() != values ||
        cr.end().base() != values || reversed.size() != 3 || cr.size() != 3)
        return 6;
    return cr.base().begin() == values && s::move(reversed).base().end() == values + 3 ? 0 : 7;
}

asc_stl_lib_api int check_owner_access(int seed)
{
    namespace r = ::asc::std::ranges;
    namespace s = ::asc::std;
    using array = s::array<int, 2>;
    using owner = r::owning_view<array>;
    static_assert(s::is_same_v<r::iterator_t<array>, int*> && s::is_same_v<r::iterator_t<const array>, const int*>);
    static_assert(s::is_same_v<decltype(s::declval<owner&&>().base()), array&&> &&
        s::is_same_v<decltype(s::declval<const owner&&>().base()), const array&&>);
    owner owned(array{{seed, -seed}});
    const owner& co = owned;
    if (owned.begin() != owned.data() || co.begin() != co.data() || owned.end() != owned.data() + 2 ||
        co.end() != co.data() + 2 || owned.size() != 2 || co.size() != 2 || owned.empty() || co.empty())
        return 8;
    owned.base()[1] = seed + 1;
    const auto&& const_base = s::move(co).base();
    auto&& mutable_base = s::move(owned).base();
    if (&owned.base() != &co.base() || co.data()[1] != seed + 1 || &const_base != &owned.base() ||
        &mutable_base != &co.base())
        return 9;
    return 0;
}

asc_stl_lib_api int check_reference_access(int seed)
{
    namespace r = ::asc::std::ranges;
    namespace s = ::asc::std;
    using array = s::array<int, 2>;
    array external{{seed, -seed}};
    const r::ref_view<array> referenced(external);
    static_assert(!s::is_constructible_v<r::ref_view<array>, array&&>);
    if (&referenced.base() != &external || referenced.begin() != external.data() ||
        referenced.data() != external.data() || referenced.end() != external.data() + 2 || referenced.empty() ||
        referenced.size() != 2)
        return 11;
    *referenced.begin() = seed - 1;
    auto zero = r::subrange(external.data(), external.data());
    r::ref_view<decltype(zero)> empty_ref(zero);
    if (external[0] != seed - 1 || !empty_ref.empty() || empty_ref.size() != 0 || empty_ref.begin() != empty_ref.end())
        return 12;
    if (r::begin(external) != external.data() || r::end(external) != external.data() + 2 || r::size(zero) != 0 ||
        r::size(external) != 2 || r::ssize(external) != 2 || r::ssize(zero) != 0)
        return 13;
    static_assert(s::is_signed_v<decltype(r::ssize(zero))>);
    return 0;
}

asc_stl_lib_api int access(int seed)
{
    namespace r = ::asc::std::ranges;
    namespace s = ::asc::std;
    using no_values = r::empty_view<int>;
    static_assert(no_values::begin() == nullptr && no_values::end() == nullptr);
    static_assert(no_values::data() == nullptr && no_values::size() == 0 && no_values::empty());
    if (const int failure = check_owner_access(seed))
        return failure;
    r::owning_view<s::array<int, 0>> empty_owner;
    const auto& ce = empty_owner;
    if (!ce.empty() || ce.size() != 0 || ce.begin() != ce.end())
        return 10;
    if (const int failure = check_reference_access(seed))
        return failure;
    r::single_view<int> one(s::in_place, seed);
    const auto& cs = one;
    static_assert(s::is_same_v<decltype(cs.data()), const int*>);
    if (one.begin() != one.data() || cs.begin() != cs.data() || one.end() != one.data() + 1 ||
        cs.end() != cs.data() + 1 || *cs.begin() != seed)
        return 14;
    *one.data() = -seed;
    return *cs.data() == -seed ? 0 : 15;
}
}  // namespace view_access

asc_stl_lib_api int check_view_access_boundaries(int seed)
{
    if (int status = view_access::adapted(seed))
        return status;
    return view_access::access(seed);
}
}  // namespace asc_stl_test_ranges

#endif  // asc_stl_lib_guard_test_cases_asc_std_ranges_support_view_access_boundaries_h
