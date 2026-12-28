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
#include <array>
#include <tuple>
#include <type_traits>

using pair_of_ints = asc::std::array<int, 2>;
static_assert(std::tuple_size_v<asc::std::array<int, 0>> == 0);
static_assert(std::tuple_size_v<const pair_of_ints> == 2);
static_assert(std::is_same_v<std::tuple_element_t<1, const pair_of_ints>, const int>);

constexpr bool check_bindings()
{
    pair_of_ints values{{1, 2}};
    auto& [x, y] = values;
    const auto& [cx, cy] = values;
    static_assert(!std::is_assignable_v<decltype((cx)), int>);
    auto [a, b] = values;
    x = 7;
    y = 8;
    return a == 1 && b == 2 && cx == 7 && cy == 8 && &cx == &values[0] && &y == &values[1];
}

static_assert(check_bindings());

int main()
{
    return check_bindings() ? 0 : 1;
}
