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

#include <asc/std/span>
#include <type_traits>
#include <utility>
#include "../../../../support/checked_access.h"

namespace {
using asc_stl_test::throws_out_of_range;
using fixed = asc::std::span<int, 2>;
using dynamic = asc::std::span<int>;
using readonly = asc::std::span<const int>;

static_assert(std::is_same_v<decltype(std::declval<const fixed&>().at(0)), int&>);
static_assert(std::is_same_v<decltype(std::declval<const dynamic&>().at(0)), int&>);
static_assert(std::is_same_v<decltype(std::declval<const readonly&>().at(0)), const int&>);
static_assert(!noexcept(std::declval<const fixed&>().at(0)));
static_assert(!noexcept(std::declval<const dynamic&>().at(0)));

constexpr bool checked_reference()
{
    int data[] = {1, 2};
    const fixed a(data);
    const dynamic b(data);
    const readonly c(data);
    a.at(0) = 3;
    b.at(1) = 5;
    return &a.at(0) == data && &b.at(1) == data + 1 && c.at(0) == 3 && c.at(1) == 5;
}
static_assert(checked_reference());
}  // namespace

int main()
{
    int data[] = {1, 2};
    const fixed a(data);
    const readonly b(data);
    const asc::std::span<int, 0> zero;
    const dynamic empty;
    if (!checked_reference() || !throws_out_of_range([&] { (void)a.at(a.size()); }) ||
        !throws_out_of_range([&] { (void)b.at(b.size() + 1); }))
        return 1;
    if (!throws_out_of_range([&] { (void)zero.at(0); }) || !throws_out_of_range([&] { (void)empty.at(0); }))
        return 2;
    return a.data() == data && b.size() == 2 && data[0] == 1 && data[1] == 2 ? 0 : 3;
}
