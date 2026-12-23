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

#ifndef asc_stl_lib_guard_test_cases_asc_std_cstdint_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_cstdint_device_checks_h

#include <asc/std/cstddef>
#include <asc/std/cstdint>
#include "integer_limits.h"

namespace asc_stl_test_cstdint {
template <class Signed, class Unsigned, unsigned Bits>
CANN_ASC_STL_API constexpr bool exact_width()
{
    static_assert(asc::std::numeric_limits<Signed>::digits == Bits - 1);
    static_assert(asc::std::numeric_limits<Unsigned>::digits == Bits);
    const auto high = asc::std::numeric_limits<Unsigned>::max();
    return static_cast<Unsigned>(Signed{-1}) == high && static_cast<Unsigned>(high + 1U) == 0 &&
        asc::std::numeric_limits<Signed>::min() == -asc::std::numeric_limits<Signed>::max() - 1;
}

CANN_ASC_STL_API int check(int seed = 7)
{
    namespace s = asc::std;
    static_assert(exact_width<s::int8_t, s::uint8_t, 8>());
    static_assert(exact_width<s::int16_t, s::uint16_t, 16>());
    static_assert(exact_width<s::int32_t, s::uint32_t, 32>());
    static_assert(exact_width<s::int64_t, s::uint64_t, 64>());
    static_assert(PTRDIFF_MAX == s::numeric_limits<s::ptrdiff_t>::max());
    static_assert(PTRDIFF_MIN == s::numeric_limits<s::ptrdiff_t>::min());
    static_assert(SIZE_MAX == s::numeric_limits<s::size_t>::max());
    const s::intptr_t signed_address = reinterpret_cast<s::intptr_t>(&seed);
    const s::uintptr_t unsigned_address = reinterpret_cast<s::uintptr_t>(&seed);
    return reinterpret_cast<int*>(signed_address) != &seed || reinterpret_cast<int*>(unsigned_address) != &seed;
}
}  // namespace asc_stl_test_cstdint

#endif  // asc_stl_lib_guard_test_cases_asc_std_cstdint_device_checks_h
