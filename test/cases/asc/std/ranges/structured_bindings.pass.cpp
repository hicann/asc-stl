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

#include <asc/std/ranges>
#include <tuple>
#include <type_traits>

namespace s = asc::std;
using counted = s::counted_iterator<int*>;
using range = s::ranges::subrange<counted, s::default_sentinel_t>;
static_assert(std::tuple_size_v<const range> == 2);
static_assert(std::is_same_v<std::tuple_element_t<0, const range>, counted>);
static_assert(std::is_same_v<std::tuple_element_t<1, const range>, s::default_sentinel_t>);

constexpr bool check_bindings()
{
    int values[] = {1, 2};
    const range part(counted(values, 2), s::default_sentinel);
    const auto& [it, last] = part;
    static_assert(std::is_same_v<decltype(it), counted>);
    static_assert(std::is_same_v<decltype(last), s::default_sentinel_t>);
    // Even a reference binding gets copies of the two endpoints.
    ++it;
    *it = 7;
    return it != last && it.count() == 1 && part.begin().count() == 2 && values[1] == 7;
}

static_assert(check_bindings());

int main()
{
    return check_bindings() ? 0 : 1;
}
