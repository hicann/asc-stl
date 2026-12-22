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

// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <asc/std/algorithm>
#include <simt_api/device_sync_functions.h>
#include <simt_api/device_warp_functions.h>

namespace selection {

// One 256-thread block scans the chunk counts, in order, in-place.
// Each warp owns a disjoint range and reads contiguous strips of 32 counts.
__global__ void exclusive_offsets(unsigned* counts, unsigned size)
{
    __ubuf__ unsigned warp_prefix[8];
    const unsigned lane = threadIdx.x % 32;
    const unsigned warp = threadIdx.x / 32;
    const unsigned width = ((size + 255) / 256) * 32;
    const unsigned begin = warp * width;
    const unsigned end = asc::std::min(begin + width, size);
    unsigned local = 0;
    for (unsigned i = begin + lane; i < end; i += 32) local += counts[i];
    const unsigned sum = asc_reduce_add(static_cast<int>(local));
    if (lane == 0) warp_prefix[warp] = sum;
    asc_syncthreads();

    if (warp == 0) {
        const unsigned value = lane < 8 ? warp_prefix[lane] : 0;
        unsigned inclusive = value;
        for (unsigned delta = 1; delta < 8; delta *= 2) {
            const unsigned prior = asc_shfl_up(inclusive, delta, 32);
            if (lane >= delta) inclusive += prior;
        }
        if (lane < 8) warp_prefix[lane] = inclusive - value;
        if (lane == 7) counts[size] = inclusive;
    }
    asc_syncthreads();

    unsigned carry = warp_prefix[warp];
    for (unsigned first = begin; first < end; first += 32) {
        const unsigned index = first + lane;
        const unsigned value = index < end ? counts[index] : 0;
        unsigned inclusive = value;
        for (unsigned delta = 1; delta < 32; delta *= 2) {
            const unsigned prior = asc_shfl_up(inclusive, delta, 32);
            if (lane >= delta) inclusive += prior;
        }
        if (index < end) counts[index] = carry + inclusive - value;
        carry += asc_shfl(inclusive, 31, 32);
    }
}

} // namespace selection
