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

#include <asc/functional>
#include <asc/std/tuple>

#include <cmath>
#include <limits>
#include <type_traits>

#ifndef asc_stl_lib_experimental_functional
#error "Expected the experimental <asc/functional>"
#endif

namespace {

struct tagged_value {
    int key;
    int tag;

    friend constexpr bool operator<(const tagged_value& left, const tagged_value& right) noexcept
    {
        return left.key < right.key;
    }
};

static_assert(asc::always_true{}(42) && !asc::always_false{}(42));
constexpr auto equals_seven = asc::equal_to_value{7u};
static_assert(equals_seven(7ul) && !equals_seven(8ul));

static_assert(asc::minimum<>{}(3, 8l) == 3);
static_assert(std::is_same_v<decltype(asc::minimum<>{}(3, 8l)), long>);
static_assert(asc::maximum<int>{}(3, 8) == 8);
static_assert(asc::minimum<tagged_value>{}({1, 2}, {1, 3}).tag == 2);
static_assert(asc::maximum<tagged_value>{}({1, 2}, {1, 3}).tag == 2);

struct qualified_callable {
    constexpr int operator()(int a, int b) & noexcept
    {
        return a + b + 1;
    }
    constexpr int operator()(int a, int b) const& noexcept
    {
        return a + b + 2;
    }
    constexpr int operator()(int a, int b) && noexcept
    {
        return a + b + 3;
    }
    constexpr int operator()(int a, int b) const&& noexcept
    {
        return a + b + 4;
    }
};

struct return_first {
    constexpr int& operator()(int& a, int&) const noexcept
    {
        return a;
    }
};

constexpr bool zip_call_protocol()
{
    auto args = asc::std::make_tuple(3, 5);
    auto mutable_fn = asc::make_zip_function(qualified_callable{});
    const asc::zip_function const_fn(qualified_callable{});
    return mutable_fn(args) == 9 && const_fn(args) == 10 && asc::std::move(mutable_fn)(args) == 11 &&
        asc::std::move(const_fn)(args) == 12;
}

static_assert(zip_call_protocol());
static_assert(!std::is_invocable_v<asc::zip_function<qualified_callable>&, int>);
static_assert(noexcept(asc::zip_function<qualified_callable>{}(asc::std::declval<asc::std::tuple<int, int>&>())));

static_assert(asc::is_commutative_v<asc::std::plus<>, unsigned>);
static_assert(asc::is_associative_v<asc::std::plus<>, unsigned>);
static_assert(!asc::is_associative_v<asc::std::plus<>, int>);
static_assert(asc::has_identity_element_v<asc::std::plus<>, int>);
static_assert(asc::identity_element<asc::std::plus<>, int>() == 0);
static_assert(asc::identity_element<asc::minimum<>, unsigned>() == std::numeric_limits<unsigned>::max());
static_assert(asc::has_absorbing_element_v<asc::std::bit_or<>, unsigned>);
static_assert(asc::absorbing_element<asc::std::bit_or<>, unsigned>() == std::numeric_limits<unsigned>::max());
static_assert(asc::identity_element<asc::std::logical_and<>, bool>());
static_assert(!asc::absorbing_element<asc::std::logical_and<>, bool>());
static_assert(!asc::has_identity_element_v<asc::std::plus<>, float>);

template <class T>
constexpr bool character_extrema()
{
    return asc::is_associative_v<asc::minimum<>, T> && asc::is_commutative_v<asc::maximum<T>, T> &&
        asc::identity_element<asc::minimum<>, T>() == std::numeric_limits<T>::max() &&
        asc::absorbing_element<asc::maximum<T>, T>() == std::numeric_limits<T>::max() &&
        !asc::has_identity_element_v<asc::std::plus<>, T> && !asc::is_commutative_v<asc::std::bit_or<>, T>;
}

static_assert(character_extrema<char>() && character_extrema<wchar_t>());
static_assert(character_extrema<char16_t>() && character_extrema<char32_t>());
#if CANN_ASC_STL_DETAIL_HAS_CHAR8_T()
static_assert(character_extrema<char8_t>());
#endif

#if CANN_ASC_STL_DETAIL_HAS_INT128()
static_assert(!asc::has_identity_element_v<asc::std::plus<>, __int128_t>);
static_assert(!asc::has_identity_element_v<asc::std::plus<>, __uint128_t>);
#endif

}  // namespace

int main()
{
    int first = 4;
    int second = 6;
    const auto read_first = asc::make_zip_function(return_first{});
    const auto refs = asc::std::tie(first, second);
    static_assert(std::is_same_v<decltype(read_first(refs)), int&>);
    read_first(refs) = 13;

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const bool keeps_left = std::isnan(asc::minimum<float>{}(nan, 2.f)) && asc::minimum<float>{}(2.f, nan) == 2.f &&
        std::signbit(asc::maximum<float>{}(-0.f, 0.f));
    return keeps_left && first == 13 && second == 6 ? 0 : 1;
}
