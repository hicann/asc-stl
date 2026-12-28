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

static_assert(asc_stl_lib_detail_assertions_enabled == asc_stl_lib_test_expect_check);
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
#if !asc_stl_lib_test_expect_check
static_assert(s::div(3, 0).quot == 3 && s::imaxdiv(3, 0).rem == 0);
static_assert((ticks(3) / 0).count() == 3 && (ticks(3) % 0).count() == 0);
#endif

#define asc_stl_lib_test_check_invalid(operation)         \
    if (::std::strcmp(operation_name, #operation) == 0) { \
        static_cast<void>(operation);                     \
        return 2;                                         \
    }

int invalid_integral(const char* operation_name)
{
    asc_stl_lib_test_check_invalid(s::abs(lo));
    asc_stl_lib_test_check_invalid(s::abs(least));
    asc_stl_lib_test_check_invalid(s::abs(wide));
    asc_stl_lib_test_check_invalid(s::labs(least));
    asc_stl_lib_test_check_invalid(s::llabs(wide));
    asc_stl_lib_test_check_invalid(s::imaxabs(im));
    asc_stl_lib_test_check_invalid(s::div(2, 0));
    asc_stl_lib_test_check_invalid(s::div(lo, -1));
    asc_stl_lib_test_check_invalid(s::ldiv(2, 0));
    asc_stl_lib_test_check_invalid(s::div(least, -1L));
    asc_stl_lib_test_check_invalid(s::lldiv(2, 0));
    asc_stl_lib_test_check_invalid(s::div(wide, -1LL));
    asc_stl_lib_test_check_invalid(s::imaxdiv(3, 0));
    asc_stl_lib_test_check_invalid(s::imaxdiv(im, -1));
    return 0;
}

int invalid_math(const char* operation_name)
{
    s::timespec* volatile missing_time = nullptr;
    asc_stl_lib_test_check_invalid(s::frexp(1.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::frexpf(1.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::frexp(1.0, nullptr));
    asc_stl_lib_test_check_invalid(s::modf(1.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::modff(1.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::remquo(3.0F, 2.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::remquof(3.0F, 2.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::remquo(3.0, 2.0, nullptr));
    asc_stl_lib_test_check_invalid(s::remquo(3, 2.0F, nullptr));
    asc_stl_lib_test_check_invalid(s::timespec_get(missing_time, TIME_UTC));
    return 0;
}

int invalid_conversion(const char* operation_name)
{
    char text[3] = "12";
    int number = 7;
    wchar_t word[3] = L"a";
    asc_stl_lib_test_check_invalid(s::to_chars(text + 1, text, 7));
    asc_stl_lib_test_check_invalid(s::from_chars(text + 1, text, number));
    asc_stl_lib_test_check_invalid(s::wcslen(nullptr));
    asc_stl_lib_test_check_invalid(std::invoke(s::wcsncpy, word, nullptr, 1));
    asc_stl_lib_test_check_invalid(std::invoke(s::wmemmove, nullptr, word, 1));
    asc_stl_lib_test_check_invalid(s::wmemchr(static_cast<const wchar_t*>(nullptr), L'a', 1));
    asc_stl_lib_test_check_invalid(s::wcstok(word, L",", nullptr));
    asc_stl_lib_test_check_invalid(s::wcsrtombs(nullptr, nullptr, 0, nullptr));
    return 0;
}

int invalid_duration(const char* operation_name)
{
    ticks value(lo);
    asc_stl_lib_test_check_invalid(-value);
    asc_stl_lib_test_check_invalid(s::chrono::abs(value));
    asc_stl_lib_test_check_invalid(value /= 0);
    asc_stl_lib_test_check_invalid(value /= -1);
    asc_stl_lib_test_check_invalid(value %= 0);
    asc_stl_lib_test_check_invalid(value %= ticks(-1));
    asc_stl_lib_test_check_invalid(value / 0);
    asc_stl_lib_test_check_invalid(value / ticks(-1));
    asc_stl_lib_test_check_invalid(value % -1);
    asc_stl_lib_test_check_invalid(value % ticks(0));
    return 0;
}

int invalid_distribution(const char* operation_name)
{
    asc_stl_lib_test_check_invalid(integers(2, 1));
    asc_stl_lib_test_check_invalid(integers::param_type(4, 2));
    asc_stl_lib_test_check_invalid(reals(2, 1));
    asc_stl_lib_test_check_invalid(reals::param_type(4, 2));
    asc_stl_lib_test_check_invalid(reals(-biggest, biggest));
    asc_stl_lib_test_check_invalid(reals::param_type(-1, biggest));
    asc_stl_lib_test_check_invalid(reals::param_type(-biggest, 1));
    asc_stl_lib_test_check_invalid(reals(0, s::numeric_limits<float>::infinity()));
    asc_stl_lib_test_check_invalid(reals(s::numeric_limits<float>::quiet_NaN(), 1));
    return 0;
}

#undef asc_stl_lib_test_check_invalid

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
    if (!asc_stl_lib_test_expect_check || argc < 2)
        return 0;
    for (auto check : {invalid_integral, invalid_math, invalid_conversion, invalid_duration, invalid_distribution}) {
        if (int result = check(argv[1]))
            return result;
    }
    return 3;
}
