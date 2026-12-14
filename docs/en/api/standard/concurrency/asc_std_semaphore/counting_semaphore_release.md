# asc::std::counting_semaphore::release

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

`asc::std::counting_semaphore::release` increases the semaphore permits by the specified amount and lets waiters that can make progress continue execution.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
void release(long long update = 1) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `update` | Input | Nonnegative number of permits to add, of type long long. Zero adds no permit. The resulting count must be at most max(). |

## Return Value

No return value.

## Constraints

A Host object uses ordinary memory. On Ascend 950, construct the object in aligned global memory before sharing it with AI Core SIMT threads. Destroy it and reuse its storage only after all accesses and waits have ended. The synchronization type is unavailable in AI Core SIMD code.

## Example

### SIMT programming: Release permits for ready batches

Thread 0 stages the results of three tiles. An empty batch releases zero, the singleton uses the default increment, and the last batch releases two, staying within capacity three. Threads 1 to 3 acquire once each. Inputs [4,6,8] give [8,12,16].

Launch one one-dimensional block of 32 threads. Use separate global storage of at least `sizeof(asc::std::counting_semaphore<3>)` bytes aligned to `alignof(asc::std::counting_semaphore<3>)`. The separate global scratch buffer `partials` holds four integers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void publish_pending_tiles(const int* input, int* output, int* partials, void* storage)
{
    using Slots = asc::std::counting_semaphore<3>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Slots(0);
    }
    asc_syncthreads();
    auto* slots = static_cast<Slots*>(storage);
    if (lane == 0) {
        slots->release(0);
        partials[0] = 2 * input[0];
        slots->release();
        partials[1] = 2 * input[1];
        partials[2] = 2 * input[2];
        slots->release(2);
    }
    asc_syncthreads();
    if (lane >= 1 && lane <= 3) {
        slots->acquire();
        output[lane - 1] = partials[lane - 1];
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
