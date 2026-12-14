# asc::std::counting_semaphore::try_acquire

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

`asc::std::counting_semaphore::try_acquire` attempts to consume one semaphore permit and reports the result.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
bool try_acquire() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns true after taking one permit, or false when it observes a zero count. |

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

### SIMT programming: Try to take an optional bias update

Thread 1 checks for a bias update in two phases. With no permit it writes the base value. After thread 0 publishes the bias, the second attempt succeeds and adds it. Inputs [11,3] give [11,14].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::counting_semaphore<1>)` bytes aligned to `alignof(asc::std::counting_semaphore<1>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void take_optional_update(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<1>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 1) {
        output[0] = slots->try_acquire() ? input[0] + partials[0] : input[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        partials[0] = input[1];
        slots->release();
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = slots->try_acquire() ? input[0] + partials[0] : input[0];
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
