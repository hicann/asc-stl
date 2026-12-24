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

#ifndef asc_stl_lib_enable_host_assertions
#define asc_stl_lib_enable_host_assertions
#endif

#include <asc/std/ranges>
#include <asc/std/tuple>

int main()
{
    const asc::std::ranges::repeat_view<int, int> invalid(
        asc::std::piecewise_construct, asc::std::tuple<int>(7), asc::std::tuple<int>(-1));
    (void)invalid;
    return 0;
}
