# asc::std::binary_semaphore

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

`asc::std::binary_semaphore` provides an alias of a counting semaphore whose maximum permit count is one.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Declaration

```cpp
namespace asc::std {
using binary_semaphore = counting_semaphore<1>;
} // namespace asc::std
```

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

The copy constructor and copy assignment operator are deleted. Threads access the same synchronization object through a pointer or reference.

## Example

### SIMT programming: Publish one row mean

Thread 0 writes the integer mean of two inputs and releases one permit. Thread 1 acquires it and centers the first input using that mean. Inputs [6,10] give -2.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::binary_semaphore)` bytes aligned to `alignof(asc::std::binary_semaphore)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void publish_row_mean(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::binary_semaphore;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        partials[0] = (input[0] + input[1]) / 2;
        slots->release();
    }
    asc_syncthreads();
    if (lane == 1) {
        slots->acquire();
        output[0] = input[0] - partials[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        slots->~Slots();
    }
}
```

## Related APIs

- [API list for this header](asc_std_semaphore.md)
