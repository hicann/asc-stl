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
#include <limits>
static_assert(asc::mul_hi(-2, 3) == -1 && asc::mul_hi(-2, -3) == 0);
static_assert(asc::round_down(17, 6) == 12 && asc::round_up(17, 6) == 18);
static_assert(asc::floor_div(-7, 3) == -3 && asc::ceil_div(-7, 3) == -2);
static_assert(asc::unsigned_abs(std::numeric_limits<int>::min()) == unsigned(std::numeric_limits<int>::max()) + 1);
static_assert(asc::integer_log10(100) == 2 && asc::ceil_integer_log10(101) == 3);
int main()
{
    float s = 1, c = 0;
    asc::sincos(0.0f, &s, &c);
    return s != 0 || c != 1;
}
