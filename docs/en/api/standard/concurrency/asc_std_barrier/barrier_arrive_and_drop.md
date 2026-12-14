# asc::std::barrier::arrive_and_drop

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

Header: `<asc/std/barrier>`.

`asc::std::barrier::arrive_and_drop` arrives at the current phase and permanently reduces the expected participant count of subsequent phases.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
void arrive_and_drop();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The call registers one arrival in the current phase and reduces the expected count in every subsequent phase by one. If this arrival completes the current phase, the caller runs the completion callback.

If the last participant drops and the next phase’s expected count reaches zero, finish using the barrier and destroy it. No further arrival or wait is valid on it.

## Example

### SIMT programming: Drop a shorter input stream

Thread 1 has just one item. After publishing it, it arrives and drops out. Thread 0 merges both streams in phase one and processes the remaining item alone in phase two. Input [5,2,9] gives [7,9].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<>)` bytes aligned to `alignof(asc::std::barrier<>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void finish_short_stream(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    if (lane == 1) {
        partials[0] = input[1];
        gate->arrive_and_drop();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->arrive_and_wait();
        output[0] = input[0] + partials[0];
        gate->arrive_and_wait();
        output[1] = input[2];
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->~Gate();
    }
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
