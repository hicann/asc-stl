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

#include <asc/cmath>
#include <asc/std/limits>
#include <string_view>

int main(int argc, char** argv)
{
    if (argc != 2)
        return 2;
    volatile int zero = 0;
    volatile int largest = (asc::std::numeric_limits<int>::max)();
    float output = 0;
    const std::string_view test(argv[1]);
    if (test == "division")
        return asc::ceil_div(3, zero);
    if (test == "round-up")
        return asc::round_up(largest, 2);
    if (test == "power")
        return asc::integer_pow(largest, 2);
    if (test == "log10")
        return asc::integer_log10(zero);
    if (test == "ceil-log10")
        return asc::ceil_integer_log10(-1);
    if (test == "round-down")
        return asc::round_down(1, zero);
    if (test == "sqrt")
        return asc::integer_sqrt(-1);
    if (test == "null")
        asc::sincos(0.0f, nullptr, &output);
    if (test == "alias")
        asc::sincos(1.0f, &output, &output);
    return asc::integer_pow(3, 4) == 81 && asc::ceil_div(largest, 1) == largest ? 0 : 1;
}
