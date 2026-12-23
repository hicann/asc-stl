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

#if defined(asc_stl_lib_test_w13_w14_simt)
#include <simt_api/device_sync_functions.h>
#endif

#include "support/w13_w14_semantics.h"
#include "../../../compare/support/comparison_helpers_semantics.h"
#include "../../../bit/support/bit_count_semantics.h"

#if defined(asc_stl_lib_test_w13_w14_simt)
// Independent groups use separate blocks in one task; the next task checks four-thread synchronization.
__global__ void asc_stl_w13_w14_values_kernel(unsigned int* result)
{
    switch (blockIdx.x) {
        case 0:
            result[5] = asc_stl_w13_w14_test::evaluate_utility_cctype();
            break;
        case 1:
            result[6] = asc_stl_w13_w14_test::evaluate_bit();
            result[13] = asc_stl_bit_count_test::evaluate_runtime(result);
            break;
        case 2: {
            result[8] = asc_stl_w13_w14_test::evaluate_types();
            const auto comparison = asc_stl_comparison_helpers_test::evaluate(result + 32);
            result[8] += comparison.failures;
            result[11] = comparison.signature;
            result[12] = comparison.checks;
            result[9] = asc_stl_w13_w14_test::evaluate_cwide();
            break;
        }
        case 3:
            result[1] = asc_stl_w13_w14_test::evaluate_linalg();
            break;
        case 4:
            result[2] = asc_stl_w13_w14_test::evaluate_random();
            break;
        case 5:
            result[3] = asc_stl_w13_w14_test::evaluate_numeric();
            break;
    }
}

__global__ void asc_stl_w13_w14_sync_kernel(unsigned int* result)
{
    // The preceding task has completed every group before its totals are read.
    if (threadIdx.x == 0) {
        result[7] = result[8] + result[9];
        result[0] = result[5] + result[6] + result[7];
    }
    const unsigned int sync = asc_stl_w13_w14_test::evaluate_sync(result, 4);
    if (threadIdx.x == 0) {
        result[4] = sync;
    }
}
#else
__global__ __vector__ void asc_stl_w13_w14_kernel(__gm__ unsigned int* result)
{
    result[5] = asc_stl_w13_w14_test::evaluate_utility_cctype();
    result[6] = asc_stl_w13_w14_test::evaluate_bit();
    result[13] = asc_stl_bit_count_test::evaluate_runtime(result);
    result[8] = asc_stl_w13_w14_test::evaluate_types();
    const auto comparison = asc_stl_comparison_helpers_test::evaluate(result + 32);
    result[8] += comparison.failures;
    result[11] = comparison.signature;
    result[12] = comparison.checks;
    result[9] = asc_stl_w13_w14_test::evaluate_cwide();
    result[7] = result[8] + result[9];
    result[0] = result[5] + result[6] + result[7];
    result[1] = asc_stl_w13_w14_test::evaluate_linalg();
    result[2] = asc_stl_w13_w14_test::evaluate_random();
    result[3] = asc_stl_w13_w14_test::evaluate_numeric();
    result[4] = 0;
}
#endif

void launch_asc_stl_w13_w14(unsigned int* result, void* stream)
{
#if defined(asc_stl_lib_test_w13_w14_simt)
    asc_stl_w13_w14_values_kernel<<<6, 1, 0, stream>>>(result);
    asc_stl_w13_w14_sync_kernel<<<1, 4, 0, stream>>>(result);
#else
    asc_stl_w13_w14_kernel<<<1, nullptr, stream>>>(result);
#endif
}
