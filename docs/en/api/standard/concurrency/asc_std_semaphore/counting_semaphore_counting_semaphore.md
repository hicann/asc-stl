# asc::std::counting_semaphore::counting_semaphore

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

The constructor in `<asc/std/semaphore>` initializes an object with an explicit number of permits. One participant must finish initializing the object before it is shared.

## Function Prototype

AI Core SIMT requires the initial argument. On the Host it may be omitted and defaults to zero.

```cpp
// AI Core SIMT
explicit counting_semaphore(long long initial) noexcept;

// Host
explicit counting_semaphore(long long initial = 0) noexcept;
```

## Parameters

initial is a long long in the closed interval [0, max()]. The capacity specified by the template may differ from the number of permits currently available.

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

### SIMT programming: Initialize permits from the ready tile count

The first input gives the ready prefix length from 0 to 2, followed by two tile values. Thread 0 attempts to claim tiles in order and writes -1 for each unavailable tile. Inputs [2,8,13] and [0,8,13] give [8,13] and [-1,-1].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::counting_semaphore<2>)` bytes aligned to `alignof(asc::std::counting_semaphore<2>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void admit_ready_tiles(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<2>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(input[0]);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        for (unsigned tile = 0; tile < 2; ++tile) {
            output[tile] = slots->try_acquire() ? input[1 + tile] : -1;
        }
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## Related APIs

- [API list for this header](asc_std_semaphore.md)
