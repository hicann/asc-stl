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

#ifndef asc_stl_lib_experimental_detail_simt_precondition_h
#define asc_stl_lib_experimental_detail_simt_precondition_h

#include <asc/__detail/precondition.h>

// A SIMT vector function in a mixed CCE translation unit cannot call an
// AICore control function. Pure SIMT uses the library termination path.
#if asc_stl_lib_detail_assertions_enabled && asc_stl_lib_detail_simd_compilation()
namespace asc::detail {
// The callee qualifier must match the VF. BiSheng lowers __builtin_trap
// here to an unavailable abort symbol. Match the pure SIMT fault sequence.
__simt_callee__ inline void simt_precondition_failed() noexcept
{
    *reinterpret_cast<volatile unsigned char*>(-1) = 0;
    volatile int halt = 1;
    while (halt != 0) {
    }
}
}  // namespace asc::detail

#define asc_stl_lib_experimental_detail_simt_precondition(condition, message) \
    (static_cast<bool>(condition) ? (void)0 : ::asc::detail::simt_precondition_failed())
#else
#define asc_stl_lib_experimental_detail_simt_precondition(condition, message) \
    asc_stl_lib_detail_precondition(condition, message)
#endif

#endif  // asc_stl_lib_experimental_detail_simt_precondition_h
