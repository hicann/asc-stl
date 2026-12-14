# asc::std::latch::max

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

`asc::std::latch::max` returns the maximum value allowed by this type.

Standard semantics reference: [cppreference `latch`](https://en.cppreference.com/w/cpp/header/latch).

## Function Prototype

Member of: [`asc::std::latch`](latch.md).

```cpp
static constexpr ptrdiff_t max() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `ptrdiff_t` | Returns the maximum value allowed by this type. |

## Constraints

Call the static member `max()` directly in host or AI Core SIMT code. No synchronization object is required.

## Example

### SIMT programming: Check capacity before computing the arrival count

Each job describes its row count and tile count per row using two unsigned 64-bit integers. A thread tests whether their product fits in the latch count. Division avoids overflow in the check. Empty jobs are valid. Inputs `[(0,8),(3,4),(2^63,2)]` give `[1,1,0]`.

Launch a one-dimensional grid covering the job count and use separate input and output buffers.

```cpp
#include <asc/std/latch>
#include <asc/std/cstddef>

__global__ void validate_arrival_budget(const unsigned long long* jobs, int* valid, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto rows = jobs[2 * i];
    const auto tiles = jobs[2 * i + 1];
    constexpr auto maximum = static_cast<unsigned long long>(asc::std::latch::max());
    valid[i] = tiles == 0 || rows <= maximum / tiles;
}
```

## Related APIs

- [`asc::std::latch`](latch.md)
- [API list for this header](asc_std_latch.md)
