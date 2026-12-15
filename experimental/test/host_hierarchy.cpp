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

#include <asc/std/utility>
#include <asc/hierarchy>
#include <asc/std/algorithm>

#ifndef asc_stl_lib_experimental_hierarchy
#error "Expected the experimental <asc/hierarchy>"
#endif

namespace {

constexpr bool count_extent()
{
    unsigned long long count = 0;
    return asc::extent3d{7, 3, 2}.try_count(count) && count == 42;
}

constexpr bool count_empty_extent()
{
    unsigned long long count = 19;
    return asc::extent3d{0xffffffffu, 0xffffffffu, 0}.try_count(count) && count == 0;
}

constexpr bool count_overflow()
{
    unsigned long long count = 19;
    return !asc::extent3d{0xffffffffu, 0xffffffffu, 2}.try_count(count) && count == 19;
}

constexpr asc::launch_dimensions launch{{32, 2, 1}, {4, 1, 1}};
static_assert(launch.block == asc::extent3d{32, 2, 1});
static_assert(launch.grid == asc::extent3d{4, 1, 1});
static_assert(asc::index3d{} == asc::index3d{0, 0, 0});
static_assert(asc::index3d{0, 1, 0} != asc::index3d{0, 0, 1});
static_assert(asc::warp_size == 32);
static_assert(asc::extent3d{} == asc::extent3d{1, 1, 1});
static_assert(asc::extent3d{1, 2, 3} != asc::extent3d{3, 2, 1});
static_assert(asc::index3d{0, 0, 0} != asc::index3d{0, 0, 1});
static_assert(count_extent() && count_empty_extent() && count_overflow());

}  // namespace

int main()
{}

static_assert(noexcept(asc::extent3d{}.try_count(asc::std::declval<unsigned long long&>())));
