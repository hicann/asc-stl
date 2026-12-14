# asc::std::barrier::arrive_and_wait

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

`asc::std::barrier::arrive_and_wait` arrives at the current phase and waits for that phase to complete.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
void arrive_and_wait();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The call registers one arrival and waits for the phase to finish. If more arrivals remain, the threads responsible for them must be able to run. In a single-thread example, leave only one arrival outstanding before this call.

## Example

### SIMT programming: Center two input pairs in separate phases

In each phase thread 1 publishes the second sample and arrives. Thread 0 arrives and waits before subtracting the integer mean from the first sample. Input [6,10,15,5] gives [-2,5].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::barrier<>)` bytes aligned to `alignof(asc::std::barrier<>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

#include <asc/std/utility>

__global__ void normalize_pair_phases(const int* input, int* output, int* partials, void* storage)
{
    using Gate = asc::std::barrier<>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Gate(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<Gate*>(storage);
    for (unsigned row = 0; row < 2; ++row) {
        if (lane == 1) {
            partials[0] = input[2 * row + 1];
            gate->arrive();
        }
        asc_syncthreads();
        if (lane == 0) {
            const int first = input[2 * row];
            gate->arrive_and_wait();
            output[row] = first - (first + partials[0]) / 2;
        }
        asc_syncthreads();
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
