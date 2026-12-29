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

#include <asc/std/array>
#include <type_traits>
#include <utility>
#include "../../../../support/checked_access.h"

namespace {
using asc_stl_test::throws_out_of_range;
using values = asc::std::array<int, 2>;
using empty_values = asc::std::array<int, 0>;

static_assert(std::is_same_v<decltype(std::declval<values&>().at(0)), int&>);
static_assert(std::is_same_v<decltype(std::declval<const values&>().at(0)), const int&>);
static_assert(std::is_same_v<decltype(std::declval<empty_values&>().at(0)), int&>);
static_assert(std::is_same_v<decltype(std::declval<const empty_values&>().at(0)), const int&>);
static_assert(!noexcept(std::declval<values&>().at(0)));
static_assert(!noexcept(std::declval<const values&>().at(0)));

constexpr bool checked_reference()
{
    values a{{2, 4}};
    const values& b = a;
    a.at(1) = 7;
    return &a.at(0) == a.data() && &b.at(1) == a.data() + 1 && b.at(1) == 7;
}
static_assert(checked_reference());
}  // namespace

int main()
{
    values a{{1, 2}};
    const values& b = a;
    empty_values empty{};
    const empty_values& zero = empty;
    if (!checked_reference() || !throws_out_of_range([&] { (void)a.at(a.size()); }) ||
        !throws_out_of_range([&] { (void)b.at(b.size() + 1); }))
        return 1;
    if (!throws_out_of_range([&] { (void)empty.at(0); }) || !throws_out_of_range([&] { (void)zero.at(1); }))
        return 2;
    return a[0] == 1 && a[1] == 2 && empty.empty() ? 0 : 3;
}
