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
#include <asc/version>

#if asc_stl_lib_version < 20261023
#error "This test requires the 20261023 release or newer"
#endif
#if asc_stl_lib_has_pipeline || asc_stl_lib_has_cache || asc_stl_lib_has_numeric_types != 1
#error "Unexpected extension delivery flags"
#endif
static_assert(asc_stl_lib_version == 20261023);
static_assert(asc_stl_lib_type_identity == 201806L);
static_assert(20261231 < 20270101);
static_assert(20260131 < 20260201);

int main()
{
    return 0;
}
