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

#include <asc/std/utility>
#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
#include <asc/std/compare>
#if __has_include(<compare>)
#include <compare>
#endif
#endif
#include <type_traits>
#include <utility>
#include "support/detected.h"

template <class T>
using const_view = decltype(asc::std::as_const(std::declval<T>()));
static_assert(asc_stl_test::detected<const_view, int&> && asc_stl_test::detected<const_view, const int&>);
static_assert(!asc_stl_test::detected<const_view, int&&> && !asc_stl_test::detected<const_view, const int&&>);

using left_pair = asc::std::pair<int, int>;
using other_pair = asc::std::pair<long, int>;
template <class T>
using pair_order = decltype(asc::std::operator>=(std::declval<left_pair>(), std::declval<T>()));
template <class T>
using pair_unequal = decltype(asc::std::operator!=(std::declval<left_pair>(), std::declval<T>()));
static_assert(asc_stl_test::detected<pair_order, left_pair> && !asc_stl_test::detected<pair_order, other_pair>);
static_assert(asc_stl_test::detected<pair_unequal, left_pair> && !asc_stl_test::detected<pair_unequal, other_pair>);

#if asc_stl_lib_detail_has_cxx20()
static_assert(noexcept(std::declval<left_pair>() != std::declval<left_pair>()));
#endif

#if asc_stl_lib_detail_has_three_way_comparison() && asc_stl_lib_detail_has_concepts()
namespace {
using asc::std::pair;
#if defined(__cpp_lib_three_way_comparison)
namespace category = std;
#else
namespace category = asc::std;
#endif

struct less_only {
    int value;
    constexpr bool operator<(const less_only& other) const
    {
        return value < other.value;
    }
};

struct partial_key {
    constexpr bool operator==(const partial_key&) const
    {
        return false;
    }
    constexpr asc::std::partial_ordering operator<=>(const partial_key&) const
    {
        return asc::std::partial_ordering::unordered;
    }
};

template <class P>
using ordering = decltype(std::declval<const P&>() <=> std::declval<const P&>());
using weak_pair = pair<less_only, int>;
using nested_pair = pair<weak_pair, pair<int, float>>;
static_assert(std::is_same_v<ordering<left_pair>, category::strong_ordering>);
static_assert(std::is_same_v<ordering<weak_pair>, category::weak_ordering>);
static_assert(std::is_same_v<ordering<nested_pair>, category::partial_ordering>);
static_assert((weak_pair{less_only{2}, 0} <=> weak_pair{less_only{1}, 4}) > 0);
static_assert((pair<partial_key, int>{partial_key{}, 0} <=> pair<partial_key, int>{partial_key{}, 1}) ==
    category::partial_ordering::unordered);

struct no_order {};
struct non_boolean {
    void operator<(const non_boolean&) const;
};

template <class T>
concept has_order = requires(const T& x, const T& y) { x <=> y; };
template <class T>
concept has_equality = requires(const T& x, const T& y) { x == y; };
static_assert(has_order<weak_pair> && !has_equality<weak_pair>);
static_assert(!has_order<pair<no_order, int>> && !has_order<pair<int, non_boolean>>);
}  // namespace
#endif

int main()
{}
