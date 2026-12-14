# asc::std::latch::try_wait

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

`asc::std::latch::try_wait` non-blockingly checks whether the latch count has already reached zero.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
bool try_wait() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns true for a zero count and false while arrivals remain. The query leaves the count unchanged. |

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

### SIMT programming: Probe whether a row is ready to publish

Two nonnegative inputs contribute to a row sum. After the first arrival the count is still one, so thread 0 writes −1 to defer publication. After the second arrival it checks again and publishes the sum. Neither probe consumes an arrival. Input `[7,9]` gives `[-1,16]`.

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::latch)` bytes aligned to `alignof(asc::std::latch)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/latch>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void preview_completed_row(const int* input, int* output, int* partials, void* storage)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) asc::std::latch(2);
    }
    asc_syncthreads();
    auto* gate = static_cast<asc::std::latch*>(storage);
    if (lane == 0) {
        partials[0] = input[0];
        gate->count_down();
        output[0] = gate->try_wait() ? partials[0] : -1;
    }
    asc_syncthreads();
    if (lane == 1) {
        partials[1] = input[1];
        gate->count_down();
    }
    asc_syncthreads();
    if (lane == 0) {
        output[1] = gate->try_wait() ? partials[0] + partials[1] : -1;
        gate->~latch();
    }
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
