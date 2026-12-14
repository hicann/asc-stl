# asc::std::latch::arrive_and_wait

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

`asc::std::latch::arrive_and_wait` arrives at the current phase and waits for the phase to complete.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
void arrive_and_wait(ptrdiff_t update = 1) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `update` | Input | The number of arrivals (count decrements) this time; must be a positive number and must not exceed the remaining count; afterwards blocks waiting for the count to reach zero. |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

If the operation can wait, the threads responsible for the remaining arrivals or releases must be able to run concurrently. In a single-thread kernel, satisfy the condition before waiting.

## Example

### SIMT programming: Publish the last contribution and read the energy sum

Thread 0 squares the first two inputs, adds them and reports two arrivals. Thread 1 squares the last input, then calls `arrive_and_wait()` with the default update of one. The final contributor publishes the total energy. Input `[2,3,4]` gives 29. The sum of squares must fit in an int.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::latch)` bytes aligned to `alignof(asc::std::latch)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void finish_energy_sum(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(3);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane == 0) {
        partials[0] = input[0] * input[0] + input[1] * input[1];
        gate->count_down(2);
    }
    asc_syncthreads();
    if (lane == 1) {
        const int last = input[2] * input[2];
        gate->arrive_and_wait();
        output[0] = partials[0] + last;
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
