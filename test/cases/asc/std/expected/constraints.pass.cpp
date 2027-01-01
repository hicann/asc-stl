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

#include <asc/std/expected>
#include <utility>
#include "support/detected.h"

template <class T>
using throwing_access = decltype(std::declval<T>().value());
using result = asc::std::expected<int, short>;
static_assert(asc_stl_test::detected<throwing_access, result&> == asc_stl_lib_detail_has_host_checked_expected());
static_assert(asc_stl_test::detected<throwing_access, const result&> == asc_stl_lib_detail_has_host_checked_expected());
static_assert(asc_stl_test::detected<throwing_access, result&&> == asc_stl_lib_detail_has_host_checked_expected());
static_assert(
    asc_stl_test::detected<throwing_access, const result&&> == asc_stl_lib_detail_has_host_checked_expected());

int main()
{}
