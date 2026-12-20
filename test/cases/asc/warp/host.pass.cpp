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

/* Copyright 2026 湖北多样性算力应用创新研究院 */
#include "../../../support/b017_semantics.h"
constexpr bool mask_boundaries()
{
    asc::lane_mask mask(1u);
    mask <<= 31;
    if ((mask >> 31).value() != 1u)
        return false;
    mask >>= 31;
    return (mask << 0).value() == 1u;
}
static_assert(mask_boundaries());

int main()
{
    return asc_stl_b017_test::evaluate_common();
}
