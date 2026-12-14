# asc::std::bit_ceil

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

`asc::std::bit_ceil` returns the smallest power of two not less than the input.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T bit_ceil(T value) noexcept;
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
| `value` | Input | The unsigned integer to be rounded up to a power of two; returns the smallest power of two not less than it. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | Returns the smallest power of two not less than the input. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`. The rounded result must fit the input type. For an eight-bit unsigned char the largest valid input is 128.

## Example

### SIMT programming: Size the leaves of a row reduction

Each reduction row needs a power-of-two leaf count, with room for one neutral element even for an empty row. A thread maps one 8-bit length to its smallest sufficient tree width. The width is also 8-bit, so lengths over 128 produce the overflow marker 0 without calling `bit_ceil`. Inputs `[0, 8, 9, 127, 128, 129]` give `[1, 8, 16, 128, 128, 0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void reduction_widths(const unsigned char* lengths, unsigned char* widths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned char length = lengths[i];
    widths[i] = length <= 128 ? asc::std::bit_ceil(length) : 0;
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
