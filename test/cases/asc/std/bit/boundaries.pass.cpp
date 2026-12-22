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

#include <type_traits>

#include "device_checks.h"

template <class T, class = void>
struct can_byteswap : std::false_type {};
template <class T>
struct can_byteswap<T, std::void_t<decltype(asc::std::byteswap<T>(T{}))>> : std::true_type {};
static_assert(can_byteswap<unsigned>::value && !can_byteswap<bool>::value && !can_byteswap<const bool>::value &&
    !can_byteswap<float>::value);

int main()
{
    unsigned short word = 0x0102;
    const auto first = *reinterpret_cast<const unsigned char*>(&word);
    if ((asc::std::endian::native == asc::std::endian::little) != (first == 2))
        return 5;
    return asc_stl_test_bit::check();
}
