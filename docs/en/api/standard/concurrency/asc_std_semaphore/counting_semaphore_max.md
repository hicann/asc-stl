# asc::std::counting_semaphore::max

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

`asc::std::counting_semaphore::max` returns the maximum value allowed by this type.

Standard semantics reference: [cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore).

## Function Prototype

Member of: [`asc::std::counting_semaphore`](counting_semaphore.md).

```cpp
static constexpr long long max() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `long long` | Returns the maximum value allowed by this type. |

## Constraints

Call the static member `max()` directly in host or AI Core SIMT code. No synchronization object is required.

## Example

### SIMT programming: Limit the number of in-flight tiles

Each thread clamps one nonnegative batch size to the capacity of a three-permit semaphore. Input [0,1,3,8] gives [0,1,3,3].

Launch a one-dimensional grid covering the job count and use separate input and output buffers.

```cpp
#include <asc/std/semaphore>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void limit_inflight_tiles(const int* input, int* output, unsigned count)
{
    const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < count) {
        constexpr auto capacity = asc::std::counting_semaphore<3>::max();
        output[i] = input[i] <= capacity ? input[i] : static_cast<int>(capacity);
    }
}
```

## Related APIs

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [API list for this header](asc_std_semaphore.md)
