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
// The fallback must also compile when the builtin spelling is a keyword.
#define asc_stl_lib_detail_use_is_referenceable_fallback 1
#include <asc/std/__type_traits/is_referenceable.h>
#include "support/core_semantics.h"

static_assert(!asc::std::__asc_is_referenceable<void() const>::value);
#if !defined(asc_stl_lib_detail_builtin_is_referenceable)
static_assert(asc::std::is_same_v<asc::std::__is_referenceable<int>, asc::std::__asc_is_referenceable<int>>);
#endif

int main()
{
    return asc_stl_core_test::evaluate();
}
