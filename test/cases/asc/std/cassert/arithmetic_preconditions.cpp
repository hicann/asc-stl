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

#include <asc/std/charconv>
#include <asc/std/chrono>
#include <asc/std/cinttypes>
#include <asc/std/cmath>
#include <asc/std/cstdlib>
#include <asc/std/ctime>
#include <asc/std/cwchar>
#include <asc/std/limits>
#include <asc/std/random>
#include <cstring>
#include <functional>
#include <initializer_list>

namespace s = asc::std;
using ticks = s::chrono::duration<int>;
using integers = s::uniform_int_distribution<int>;
using reals = s::uniform_real_distribution<float>;

static_assert(CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED == EXPECT_CHECK);
constexpr auto lo = s::numeric_limits<int>::min();
constexpr auto least = s::numeric_limits<long>::min();
constexpr auto wide = s::numeric_limits<long long>::min();
constexpr auto biggest = s::numeric_limits<float>::max();
constexpr auto im = s::numeric_limits<s::intmax_t>::min();
static_assert(s::abs(lo + 1) == s::numeric_limits<int>::max());
static_assert(s::div(lo, 1).quot == lo && s::div(lo, 1).rem == 0);
static_assert(s::imaxdiv(im, 1).quot == im && s::imaxabs(im + 1) == -(im + 1));
static_assert((ticks(lo) / 1).count() == lo && (ticks(lo) % ticks(1)).count() == 0);
static_assert(ticks(-7) / ticks(2) == -3);
static_assert(integers(3, 3).a() == 3 && reals(3, 3).b() == 3);
static_assert(reals(-biggest, 0).a() == -biggest && reals(0, biggest).b() == biggest);
#if !EXPECT_CHECK
static_assert(s::div(3, 0).quot == 3 && s::imaxdiv(3, 0).rem == 0);
static_assert((ticks(3) / 0).count() == 3 && (ticks(3) % 0).count() == 0);
#endif

#define CHECK_INVALID(operation)                          \
    if (::std::strcmp(operation_name, #operation) == 0) { \
        static_cast<void>(operation);                     \
        return 2;                                         \
    }

int invalid_integral(const char* operation_name)
{
    CHECK_INVALID(s::abs(lo))
    CHECK_INVALID(s::abs(least))
    CHECK_INVALID(s::abs(wide))
    CHECK_INVALID(s::labs(least))
    CHECK_INVALID(s::llabs(wide))
    CHECK_INVALID(s::imaxabs(im))
    CHECK_INVALID(s::div(2, 0))
    CHECK_INVALID(s::div(lo, -1))
    CHECK_INVALID(s::ldiv(2, 0))
    CHECK_INVALID(s::div(least, -1L))
    CHECK_INVALID(s::lldiv(2, 0))
    CHECK_INVALID(s::div(wide, -1LL))
    CHECK_INVALID(s::imaxdiv(3, 0))
    CHECK_INVALID(s::imaxdiv(im, -1))
    return 0;
}

int invalid_math(const char* operation_name)
{
    s::timespec* volatile missing_time = nullptr;
    CHECK_INVALID(s::frexp(1.0F, nullptr))
    CHECK_INVALID(s::frexpf(1.0F, nullptr))
    CHECK_INVALID(s::frexp(1.0, nullptr))
    CHECK_INVALID(s::modf(1.0F, nullptr))
    CHECK_INVALID(s::modff(1.0F, nullptr))
    CHECK_INVALID(s::remquo(3.0F, 2.0F, nullptr))
    CHECK_INVALID(s::remquof(3.0F, 2.0F, nullptr))
    CHECK_INVALID(s::timespec_get(missing_time, TIME_UTC))
    return 0;
}

int invalid_conversion(const char* operation_name)
{
    char text[3] = "12";
    int number = 7;
    wchar_t word[3] = L"a";
    CHECK_INVALID(s::to_chars(text + 1, text, 7))
    CHECK_INVALID(s::from_chars(text + 1, text, number))
    CHECK_INVALID(s::wcslen(nullptr))
    CHECK_INVALID(std::invoke(s::wcsncpy, word, nullptr, 1))
    CHECK_INVALID(std::invoke(s::wmemmove, nullptr, word, 1))
    CHECK_INVALID(s::wmemchr(static_cast<const wchar_t*>(nullptr), L'a', 1))
    CHECK_INVALID(s::wcstok(word, L",", nullptr))
    CHECK_INVALID(s::wcsrtombs(nullptr, nullptr, 0, nullptr))
    return 0;
}

int invalid_duration(const char* operation_name)
{
    ticks value(lo);
    CHECK_INVALID(-value)
    CHECK_INVALID(s::chrono::abs(value))
    CHECK_INVALID(value /= 0)
    CHECK_INVALID(value /= -1)
    CHECK_INVALID(value %= 0)
    CHECK_INVALID(value %= ticks(-1))
    CHECK_INVALID(value / 0)
    CHECK_INVALID(value / ticks(-1))
    CHECK_INVALID(value % -1)
    CHECK_INVALID(value % ticks(0))
    return 0;
}

int invalid_distribution(const char* operation_name)
{
    CHECK_INVALID(integers(2, 1))
    CHECK_INVALID(integers::param_type(4, 2))
    CHECK_INVALID(reals(2, 1))
    CHECK_INVALID(reals::param_type(4, 2))
    CHECK_INVALID(reals(-biggest, biggest))
    CHECK_INVALID(reals::param_type(-1, biggest))
    CHECK_INVALID(reals::param_type(-biggest, 1))
    CHECK_INVALID(reals(0, s::numeric_limits<float>::infinity()))
    CHECK_INVALID(reals(s::numeric_limits<float>::quiet_NaN(), 1))
    return 0;
}

#undef CHECK_INVALID

int main(int argc, char** argv)
{
    ticks value(lo);
    if ((value /= 1).count() != lo || (value %= ticks(1)).count() != 0)
        return 1;
    char text[3] = "12";
    int number = 7;
    wchar_t word[3] = L"a";
    wchar_t* position = nullptr;
    const wchar_t* input = word;
    if (s::from_chars(text, text, number).ec != s::errc::invalid_argument || number != 7 ||
        s::to_chars(text, text, 1).ec != s::errc::value_too_large || s::wcsrtombs(nullptr, &input, 0, nullptr) != 1 ||
        input != word || s::wcstok(word, L",", &position) != word || s::wcstok(nullptr, L",", &position) != nullptr)
        return 1;
    if (!EXPECT_CHECK || argc < 2)
        return 0;
    for (auto check : {invalid_integral, invalid_math, invalid_conversion, invalid_duration, invalid_distribution}) {
        if (int result = check(argv[1]))
            return result;
    }
    return 3;
}
