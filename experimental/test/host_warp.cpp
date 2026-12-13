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

#include <asc/warp>
constexpr bool check_masks()
{
    asc::lane_mask mask{1};
    mask <<= 31;
    mask |= asc::lane_mask{1};
    mask ^= asc::lane_mask{1};
    mask &= asc::lane_mask::all();
    mask >>= 31;
    return mask.value() == 1 && (mask << 32) == asc::lane_mask::none() && (mask >> -1) == asc::lane_mask::none() &&
        (~mask).value() == ~1u && (mask | asc::lane_mask{2}).value() == 3 && (mask ^ mask).value() == 0 &&
        (mask & asc::lane_mask::none()).value() == 0;
}
static_assert(check_masks());
static_assert(asc::lane_mask{}.value() == 0);
static_assert(asc::lane_mask::all().value() == ~0u);
static_assert((asc::lane_mask{1} << -1) == asc::lane_mask::none());
static_assert((asc::lane_mask{1} >> 32) == asc::lane_mask::none());
int main()
{}
