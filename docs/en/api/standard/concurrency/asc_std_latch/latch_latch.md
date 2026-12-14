# asc::std::latch::latch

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

`asc::std::latch::latch` initializes a `latch` object with the constructor form listed on this page.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

```cpp
constexpr explicit latch(ptrdiff_t expected) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `expected` | Input | Signed ptrdiff_t initial count in [0, max()]. Zero allows waits to return immediately. |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

### SIMT programming: Initialize from the number of active channels

The channel count ranges from 0 to 4. Thread 0 initializes the counter to the actual number of contributors. Exactly that many threads copy their channel values and arrive. With `[4,6,2]` and three channels the sum is 12. With zero channels the counter starts open and the sum is 0. Provide four temporary integer slots.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::latch)` bytes aligned to `alignof(asc::std::latch)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void sum_active_channels(const int* input, int* output, int* partials, void* storage, unsigned channels)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(channels);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane < channels) {
        partials[lane] = input[lane];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->wait();
        int total = 0;
        for (unsigned c = 0; c < channels; ++c) {
            total += partials[c];
        }
        output[0] = total;
        gate->~latch();
    }
}
```

## Related APIs

- [API list for this header](asc_std_latch.md)
