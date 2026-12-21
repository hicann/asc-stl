# asc::std::div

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

Header: `<asc/std/cstdlib>`.

`asc::std::div` computes both the integer quotient and remainder and returns the corresponding result structure.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
constexpr div_t div(int numerator, int denominator) noexcept;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
constexpr ldiv_t div(long numerator, long denominator) noexcept;
} // namespace asc::std
```

### Prototype 3

```cpp
namespace asc::std {
constexpr lldiv_t div(long long numerator, long long denominator) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `int`. |
| `denominator` | Input | The divisor, of type `int`. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `long`. |
| `denominator` | Input | The divisor, of type `long`. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `long long`. |
| `denominator` | Input | The divisor, of type `long long`. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `div_t` | `quot` holds the quotient and `rem` the remainder. Both have type `int`. |
| Prototype 2 | `ldiv_t` | `quot` holds the quotient and `rem` the remainder. Both have type `long`. |
| Prototype 3 | `lldiv_t` | `quot` holds the quotient and `rem` the remainder. Both have type `long long`. |

## Constraints

The divisor must be nonzero and the quotient representable. Assertions diagnose division by zero and division of the signed minimum by `-1`. With assertions disabled, a zero divisor is still treated as `1`.

## Example

### SIMT · Recover pixel coordinates from flat indices

Inputs are nonnegative pixel indices in an image of width eight. The quotient is the row and the remainder is the column. Each thread handles one record in a one-dimensional grid. Input `[0, 7, 8, 19]` produces consecutive output words `[0, 0, 0, 7, 1, 0, 2, 3]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void pixel_coordinates(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int position = input[i];
    const asc::std::div_t location = asc::std::div(position, 8);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

### SIMD · Gather the first channel of two-channel tiles

Each record contains two consecutive channels of eight integers each. Divide the source tile index into a record and channel index and transfer channel zero. Launch two vector cores per record and use separate 32-byte-aligned input and output buffers. Two records containing `0…31` produce `0…7` and `16…23`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_channel_zero(__gm__ int* data, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<int>(block_idx);
    const auto location = asc::std::div(tile, 2);
    const auto row = static_cast<asc::std::size_t>(location.quot);
    if (row >= count || location.rem != 0) {
        return;
    }
    __ubuf__ int channel[8];
    asc_copy_gm2ub(channel, data + 16 * row, sizeof(channel));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, channel, sizeof(channel));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
