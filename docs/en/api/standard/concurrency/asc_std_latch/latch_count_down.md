# asc::std::latch::count_down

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

`asc::std::latch::count_down` decrements the latch count without waiting for it to reach zero.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
void count_down(ptrdiff_t update = 1) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `update` | Input | The amount by which the count is decremented this time; must be a positive number and must not exceed the remaining count. |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

### SIMT programming: Report more than one completed tile at once

The three inputs are partial sums for three tiles. Thread 0 combines the first two and calls `count_down(2)`. Thread 1 handles the last tile and uses the default update of one. The initial count is the number of tiles, three. Input `[6,2,9]` gives 17.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::latch)` bytes aligned to `alignof(asc::std::latch)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void publish_tile_partials(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(3);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane == 0) {
        partials[0] = input[0] + input[1];
        gate->count_down(2);
    } else if (lane == 1) {
        partials[1] = input[2];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        gate->wait();
        output[0] = partials[0] + partials[1];
        gate->~latch();
    }
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
