# asc::std::counting_semaphore::acquire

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

Header: `<asc/std/semaphore>`.

`asc::std::counting_semaphore::acquire` waits for and consumes one semaphore permit.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
void acquire() noexcept;
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

If the operation can wait, the threads responsible for the remaining arrivals or releases must be able to run concurrently. In a single-thread kernel, satisfy the condition before waiting.

## Example

### SIMT programming: Acquire a published tile scale

Thread 0 publishes a scale shared by two channels and releases two permits. Threads 1 and 2 each acquire one before reading the scale. With scale 3 and channel values 5 and 7, the output is [15,21].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::counting_semaphore<2>)` bytes aligned to `alignof(asc::std::counting_semaphore<2>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void acquire_tile_scale(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<2>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        partials[0] = input[0];
        slots->release(2);
    }
    asc_syncthreads();
    if (lane == 1 || lane == 2) {
        slots->acquire();
        output[lane - 1] = partials[0] * input[lane];
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## Related APIs

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [API list for this header](asc_std_semaphore.md)
