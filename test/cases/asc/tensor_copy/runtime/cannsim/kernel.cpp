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

#if defined(asc_stl_lib_test_w08_simt)
#include <simt_api/device_sync_functions.h>
#endif

#include "../semantics.h"

#if defined(asc_stl_lib_test_w08_simt)
__global__ void asc_stl_w08_cannsim_kernel(unsigned int* result)
{
    asc_stl_w08_runtime::evaluate_simt(result, 4);
}
void launch_asc_stl_w08_cannsim(unsigned int* result, const unsigned int*, void* stream)
{
    asc_stl_w08_cannsim_kernel<<<1, 4, 0, stream>>>(result);
}
#else
__global__ __vector__ void asc_stl_w08_cannsim_kernel(__gm__ unsigned int* result, __gm__ const unsigned int* input)
{
    asc_stl_w08_runtime::evaluate_simd(result, input);
}
void launch_asc_stl_w08_cannsim(unsigned int* result, const unsigned int* input, void* stream)
{
    asc_stl_w08_cannsim_kernel<<<1, nullptr, stream>>>(result, input);
}
#endif
