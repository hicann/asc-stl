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

#ifndef CANN_ASC_STL_ASC___VERSION_PRODUCT_H
#define CANN_ASC_STL_ASC___VERSION_PRODUCT_H

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

// Fixed Gregorian release date (YYYYMMDD), maintained by the release process.
// Keep these four definitions in sync with docs/release/extension_features.json.
#define asc_stl_lib_version 20261023

// Package delivery flags, identical in Host, SIMD and SIMT compilation.
// Set to 1 only after the registered baseline API and its acceptance are delivered.
// Operation-specific hardware and compilation requirements belong to each API.
#define asc_stl_lib_has_pipeline 0
#define asc_stl_lib_has_numeric_types 1
#define asc_stl_lib_has_cache 0

#endif  // CANN_ASC_STL_ASC___VERSION_PRODUCT_H
