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

#include <asc/bit>
#include <asc/std/limits>
#include <asc/std/type_traits>

template <class T>
constexpr bool check_word()
{
    constexpr int width = sizeof(T) * 8;
    constexpr T high = T{1} << (width - 1);
    constexpr T full = ~T{0};
    return asc::bit_reverse(T{1}) == high && asc::bit_reverse(high) == T{1} && asc::bit_reverse(T{0}) == 0 &&
        asc::bitmask<T>(0, width) == full && asc::bitmask<T>(width, 0) == 0 && asc::bitmask<T>(-1, 1) == 0 &&
        asc::bitmask<T>(width - 1, 2) == 0 && asc::bitfield_insert(full, T{0}, width - 1, 1) == full - high &&
        asc::bitfield_insert(high, full, width, 1) == high && asc::bitfield_extract(high, width - 1, 1) == 1 &&
        asc::bitfield_extract(high, 0, -1) == 0 && asc::bit_fns(T{10}, 1) == 3 && asc::bit_fns(T{10}, -1) == -1 &&
        asc::bit_fns(T{10}, 2) == -1 && asc::bit_fns(T{0}, 0) == -1 &&
        asc::bitmask<T>((asc::std::numeric_limits<int>::max)(), 1) == 0;
}
static_assert(check_word<asc::std::uint32_t>() && check_word<asc::std::uint64_t>());
static_assert(asc::bitmask(4, 4) == 0xf0u);
int main()
{}
