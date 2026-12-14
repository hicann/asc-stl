# asc::std::barrier::max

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

`asc::std::barrier::max` returns the largest initial arrival count accepted by the constructor, 9223372036854775807.

This interface is available on the Host and in AI Core SIMT programming.

Standard semantics reference: [cppreference `barrier`](https://en.cppreference.com/w/cpp/header/barrier).

## Function Prototype

Member of: [`asc::std::barrier`](barrier.md).

```cpp
static constexpr long long max() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `long long` | Returns 9223372036854775807, the maximum initial arrival count. |

## Constraints

This static member can be queried as `barrier<>::max()` without constructing a barrier object.

## Example

### SIMT programming: Validate logical arrival budgets

Each thread checks one unsigned 64-bit logical stripe count against the largest representable barrier count. Input [0,1,9223372036854775807,9223372036854775808] gives [1,1,1,0].

Launch a one-dimensional grid covering the job count and use separate input and output buffers.

```cpp
#include <asc/std/barrier>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void check_phase_capacity(const unsigned long long* input, int* output, unsigned count)
{
    const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < count) {
        constexpr auto limit = static_cast<unsigned long long>(asc::std::barrier<>::max());
        output[i] = input[i] <= limit;
    }
}
```

## Related APIs

- [`asc::std::barrier`](barrier.md)
- [API list for this header](asc_std_barrier.md)
