# asc::std::has_single_bit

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

Header: `<asc/std/bit>`.

`asc::std::has_single_bit` determines whether an unsigned value has exactly one set bit.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr bool has_single_bit(T value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Unsigned integer type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer value to be checked; determines whether it has exactly one binary bit set to 1 (that is, a power of two). |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | True exactly when one bit is set. Zero gives false. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

### SIMT programming: Select write slots in circular windows

Each thread reads a pair of 32-bit unsigned values: ring capacity and logical write index. A power-of-two capacity allows masking the index. Other positive capacities use modulo. With zero capacity the thread returns `0xffffffffu` to mark the unavailable slot. Input `[(8, 11), (6, 11), (0, 11)]` gives `[3, 5, 0xffffffff]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void select_ring_slots(const unsigned* rings, unsigned* slots, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned capacity = rings[2 * i];
    const unsigned position = rings[2 * i + 1];
    if (capacity == 0) {
        slots[i] = 0xffffffffu;
        return;
    }
    slots[i] = asc::std::has_single_bit(capacity) ? position & (capacity - 1) : position % capacity;
}
```

### SIMD programming: Copy feature tiles from a circular buffer

Each ring slot holds eight consecutive unsigned values. Allocate `capacity × 8` input elements and eight output elements per launched core in separate 32-byte-aligned buffers. Each core handles one tile starting at logical index `first`. The control code selects the wrapping calculation before the DMA transfer. With capacity 4, `first = 3` and two cores, the output receives slots 3 and 0 in order. Zero capacity leaves both buffers untouched.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void read_ring_tiles(__gm__ unsigned* ring, __gm__ unsigned* output,
                                           unsigned capacity, unsigned first)
{
    asc_init();
    if (capacity == 0) {
        return;
    }
    const asc::std::size_t i = block_idx;
    const auto logical = i + first;
    const auto slot = asc::std::has_single_bit(capacity) ? logical & (capacity - 1) : logical % capacity;
    __ubuf__ unsigned tile[8];
    asc_copy_gm2ub(tile, ring + 8 * slot, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * i, tile, sizeof(tile));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)

[Complete usage example](../../../../../../examples/standard/bit_flags/README_en.md).
