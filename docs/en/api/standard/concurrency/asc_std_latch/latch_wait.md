# asc::std::latch::wait

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/latch>`.

`asc::std::latch::wait` waits for the corresponding synchronization phase, count, or permits to satisfy the completion condition.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
void wait() const noexcept;
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

If the operation can wait, the threads responsible for the remaining arrivals or releases must be able to run concurrently. In a single-thread kernel, satisfy the condition before waiting.

## Example

### SIMT programming: Wait for a row sum before centering two samples

Thread 0 publishes the sum of two samples and reports the sole arrival. Both threads 0 and 1 pass the same wait and write centered values scaled by two, `2*x - sum`. Input `[3,7]` gives `[-4,4]`. All intermediate integers must be representable.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::latch)` bytes aligned to `alignof(asc::std::latch)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void center_sample_pair(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(1);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane == 0) {
        partials[0] = input[0] + input[1];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane < 2) {
        gate->wait();
        output[lane] = 2 * input[lane] - partials[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~latch();
    }
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
