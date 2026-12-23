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

#ifndef asc_stl_lib_guard_test_cases_asc_std_exception_termination_reference_h
#define asc_stl_lib_guard_test_cases_asc_std_exception_termination_reference_h

namespace asc_stl_test_exception {

__aicore__ inline void reference_terminate()
{
#if asc_stl_lib_test_termination_reference
#if CANN_ASC_STL_USE_SIMT_LAUNCH
    *reinterpret_cast<volatile unsigned char*>(-1) = 0;
#else
    // The labels enclose exactly one instruction assembled for the current target.
    asm volatile("asc_stl_test_trap_begin:\n\ttrap\nasc_stl_test_trap_end:");
#endif
#endif
    volatile int halt = 1;
    while (halt != 0) {
    }
}

}  // namespace asc_stl_test_exception

#endif  // asc_stl_lib_guard_test_cases_asc_std_exception_termination_reference_h
