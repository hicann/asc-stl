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

#include <asc/utility>

#include <limits>
#include <type_traits>
#include <utility>

#ifndef asc_stl_lib_experimental_utility
#error "Expected the experimental <asc/utility>"
#endif

namespace {

struct append_digit {
    template <class Index>
    constexpr void operator()(Index, int& value) & noexcept
    {
        value = value * 10 + Index::value;
    }
};

struct may_throw {
    template <class Index>
    void operator()(Index) &;
};

constexpr bool check_static_for()
{
    int value = 0;
    asc::static_for<4>(append_digit{}, value);
    asc::static_for<6, 0, -2>(append_digit{}, value);
    asc::static_for<short, 1>([&](auto i) noexcept {
        static_assert(std::is_same_v<typename decltype(i)::value_type, short>);
        value += i;
    });
    asc::static_for<short, -3, 2, 2>([&](auto i) noexcept { value += i; });
    return value == 123639;
}

static_assert(check_static_for());
static_assert(noexcept(asc::static_for<4>(append_digit{}, std::declval<int&>())));
static_assert(!noexcept(asc::static_for<1>(may_throw{})));
static_assert(noexcept(asc::static_for<0>(true)));
static_assert(noexcept(asc::static_for<-1>(true)));
static_assert(noexcept(asc::static_for<0, 4, -1>(true)));
static_assert(noexcept(asc::static_for<3, 3>(true)));

static_assert(asc::in_range(3, 3, 8) && asc::in_range(8, 3, 8));
static_assert(!asc::in_range(3, 8, 3) && !asc::in_range(2, 3, 8));
static_assert(asc::in_range(0.5, 0.0, 1.0) && asc::in_range(0.5L, 0.0L, 1.0L));

constexpr float nan = std::numeric_limits<float>::quiet_NaN();
static_assert(!asc::in_range(nan, 0.f, 2.f));
static_assert(!asc::in_range(1.f, nan, 2.f));
static_assert(!asc::in_range(1.f, 0.f, nan));

}  // namespace

int main()
{}
