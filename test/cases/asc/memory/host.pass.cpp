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

#include <asc/memory>

#include <limits>

#include "support/b011_semantics.h"

static_assert(asc::aligned_size(std::numeric_limits<int>::max(), 1) == std::numeric_limits<int>::max());
static_assert(asc::aligned_size(std::numeric_limits<unsigned>::max(), 3u) == std::numeric_limits<unsigned>::max());
static_assert(asc::aligned_size(11, 7) == 14 && asc::aligned_size(11, 0) == 11);
static_assert(asc::is_aligned(std::numeric_limits<int>::min(), -1));
static_assert(!asc::is_aligned(0, 0));

constexpr bool check_views()
{
    int data[2] = {1, 2};
    const asc::gm_span<int> gm(data, 2);
    const asc::ub_span<int> ub(data, 2);
    return gm[1] == 2 && ub[0] == 1 && gm.size_bytes() == sizeof(data) && ub.size_bytes() == sizeof(data) &&
        gm.subspan(2, 0).empty() && ub.last(3).empty() && gm.first(3).empty() && ub.subspan(1, 2).empty();
}
static_assert(check_views());

int main()
{
    return asc_stl_b011_test::evaluate_runtime();
}
