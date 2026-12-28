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

#include <asc/std/complex>
#include <complex>
#include <tuple>
#include <type_traits>

using number = asc::std::complex<float>;
static_assert(std::tuple_size_v<number> == 2);
static_assert(std::is_same_v<std::tuple_element_t<0, const number>, const float>);

constexpr bool check_bindings()
{
    number z{1.0F, 2.0F};
    auto& [re, im] = z;
    const auto& [cre, cim] = z;
    static_assert(!std::is_assignable_v<decltype((cim)), float>);
    auto [x, y] = z;
    re = 3.0F;
    im = 4.0F;
    return x == 1.0F && y == 2.0F && z.real() == 3.0F && z.imag() == 4.0F && cre == re && cim == im;
}

static_assert(check_bindings());

int main()
{
    return check_bindings() ? 0 : 1;
}
