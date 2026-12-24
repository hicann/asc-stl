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

#ifndef asc_stl_lib_guard_std_detail_bit_endian_h
#define asc_stl_lib_guard_std_detail_bit_endian_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>

// Centralized endianness probing, inlined here with #ifndef guards so a future
// centralized definition in <asc/__config> wins.
#ifndef asc_stl_lib_detail_endian_little
#define asc_stl_lib_detail_endian_little() 0xDEAD
#endif  // asc_stl_lib_detail_endian_little

#ifndef asc_stl_lib_detail_endian_big
#define asc_stl_lib_detail_endian_big() 0xFACE
#endif  // asc_stl_lib_detail_endian_big

#ifndef asc_stl_lib_detail_endian_pdp
#define asc_stl_lib_detail_endian_pdp() 0xBEEF
#endif  // asc_stl_lib_detail_endian_pdp

#ifndef asc_stl_lib_detail_endian_native
#if asc_stl_lib_detail_device_compilation() || __LITTLE_ENDIAN__
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_little()
#elif __BIG_ENDIAN__
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_big()
#elif defined(__BYTE_ORDER__)
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_little()
#elif __BYTE_ORDER__ == __ORDER_PDP_ENDIAN__
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_pdp()
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_big()
#endif  // __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#elif __has_include(<endian.h>)
#include <endian.h>
#if __BYTE_ORDER == __LITTLE_ENDIAN
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_little()
#elif __BYTE_ORDER == __PDP_ENDIAN
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_pdp()
#elif __BYTE_ORDER == __BIG_ENDIAN
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_big()
#endif  // __BYTE_ORDER == __BIG_ENDIAN
#endif  // ^^^ has endian.h ^^^

#if !defined(asc_stl_lib_detail_endian_native)
// Failed to determine the endianness of the host architecture; default to
// little-endian in that case.
#define asc_stl_lib_detail_endian_native() asc_stl_lib_detail_endian_little()
#endif  // !defined(asc_stl_lib_detail_endian_native)
#endif  // asc_stl_lib_detail_endian_native

CANN_ASC_STL_BEGIN_NAMESPACE

enum class endian {
    little = asc_stl_lib_detail_endian_little(),
    big = asc_stl_lib_detail_endian_big(),
    native = asc_stl_lib_detail_endian_native(),
};

static_assert(endian::native == endian::little || endian::native == endian::big,
    "mixed endianness is not a scalar representation");
static_assert(endian::little != endian::big, "the little and big encodings must be distinct");

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_bit_endian_h
