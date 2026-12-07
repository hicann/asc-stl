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

#pragma once

#include <asc/std/cinttypes>
#include <asc/std/limits>
#include <asc/std/type_traits>

namespace asc_stl_test_cinttypes {

CANN_ASC_STL_API int check(int seed = 7)
{
    static_assert(
        asc::std::is_same_v<asc::std::intmax_t, long> && !asc::std::is_same_v<asc::std::intmax_t, unsigned long>);
    static_assert(
        asc::std::is_same_v<asc::std::uintmax_t, unsigned long> && !asc::std::is_same_v<asc::std::uintmax_t, long>);
    static_assert(sizeof(PRIdMAX) == 3 && PRIdMAX[0] == 'l' && PRIdMAX[1] == 'd' && PRIdMAX[2] == 0);
    static_assert(sizeof(PRIuMAX) == 3 && PRIuMAX[0] == 'l' && PRIuMAX[1] == 'u' && PRIuMAX[2] == 0);
    static_assert(sizeof(asc::std::intmax_t) == sizeof(asc::std::uintmax_t));
    static_assert(asc::std::imaxabs(-41) == 41 && asc::std::imaxabs(0) == 0);
    using signed_type = asc::std::intmax_t;
    using unsigned_type = asc::std::uintmax_t;
    using limits = asc::std::numeric_limits<signed_type>;
    static_assert(limits::is_signed && limits::digits >= asc::std::numeric_limits<long long>::digits);
    static_assert(!asc::std::numeric_limits<unsigned_type>::is_signed &&
        asc::std::numeric_limits<unsigned_type>::digits >= asc::std::numeric_limits<unsigned long long>::digits);
    static_assert(asc::std::is_same_v<decltype(asc::std::imaxdiv_t::quot), signed_type> &&
        asc::std::is_same_v<decltype(asc::std::imaxdiv_t::rem), signed_type>);
    const signed_type offset = static_cast<unsigned>(seed) % 8U + 1;
    if (asc::std::imaxabs(-limits::max() + offset) != limits::max() - offset ||
        asc::std::imaxabs(limits::max()) != limits::max())
        return 2;
    const auto low = asc::std::imaxdiv(limits::min(), 1);
    const auto reversed = asc::std::imaxdiv(limits::min() + offset, -1);
    if (low.quot != limits::min() || low.rem != 0 || reversed.quot != -(limits::min() + offset) || reversed.rem != 0)
        return 3;
    for (int n = -19; n <= 19; ++n) {
        for (int d = -5; d <= 5; ++d) {
            if (d == 0)
                continue;
            asc::std::imaxdiv_t result = asc::std::imaxdiv(n, d);
            if (result.quot != n / d || result.rem != n % d || result.quot * d + result.rem != n)
                return 1;
        }
    }
    return 0;
}

}  // namespace asc_stl_test_cinttypes
