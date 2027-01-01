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

#include <asc/std/bitset>
#include <cstddef>
#include <type_traits>
#include <utility>
#include "../../../../support/checked_access.h"

namespace {
using asc_stl_test::throws_out_of_range;
using mask = asc::std::bitset<129>;

static_assert(std::is_same_v<decltype(std::declval<const mask&>().test(0)), bool>);
static_assert(std::is_same_v<decltype(std::declval<mask&>().set(0)), mask&>);
static_assert(std::is_same_v<decltype(std::declval<mask&>().reset(0)), mask&>);
static_assert(std::is_same_v<decltype(std::declval<mask&>().flip(0)), mask&>);
static_assert(!noexcept(std::declval<const mask&>().test(0)));
static_assert(!noexcept(std::declval<mask&>().set(0, false)));
static_assert(!noexcept(std::declval<mask&>().reset(0)));
static_assert(!noexcept(std::declval<mask&>().flip(0)));

constexpr bool valid_positions()
{
    mask bits;
    const auto& view = bits;
    if (&bits.set(63) != &bits || &bits.set(64, true) != &bits || &bits.flip(128) != &bits)
        return false;
    if (!view.test(63) || !view.test(64) || !view.test(128) || view.count() != 3)
        return false;
    if (&bits.reset(64) != &bits || bits.test(64) || !bits.test(63) || !bits.test(128))
        return false;
    bits.set(63, false).flip(128).set(0);
    return view.test(0) && !view.test(63) && !view.test(128) && view.count() == 1;
}
static_assert(valid_positions());

template <std::size_t Size>
constexpr bool whole_set()
{
    asc::std::bitset<Size> bits;
    static_assert(noexcept(bits.set()) && noexcept(bits.reset()) && noexcept(bits.flip()));
    return &bits.set() == &bits && bits.count() == Size && &bits.flip() == &bits && bits.none() &&
        &bits.set().reset() == &bits && bits.none();
}
static_assert(whole_set<0>() && whole_set<1>() && whole_set<129>());

template <std::size_t Size>
bool rejects(std::size_t position)
{
    asc::std::bitset<Size> bits(5);
    const auto saved = bits;
    const auto& view = bits;
    return throws_out_of_range([&] { (void)view.test(position); }) && bits == saved &&
        throws_out_of_range([&] { bits.set(position); }) && bits == saved &&
        throws_out_of_range([&] { bits.set(position, false); }) && bits == saved &&
        throws_out_of_range([&] { bits.reset(position); }) && bits == saved &&
        throws_out_of_range([&] { bits.flip(position); }) && bits == saved;
}
}  // namespace

int main()
{
    constexpr auto last = static_cast<std::size_t>(-1);
    if (!valid_positions() || !whole_set<0>() || !whole_set<1>() || !whole_set<129>())
        return 1;
    return rejects<0>(0) && rejects<0>(last) && rejects<1>(1) && rejects<64>(64) && rejects<65>(65) &&
            rejects<129>(129) && rejects<129>(last) ?
        0 :
        2;
}
