# asc::std::bit_floor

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

`asc::std::bit_floor` returns the largest power of two not greater than the input.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T bit_floor(T value) noexcept;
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
| `value` | Input | The unsigned integer to be rounded down to a power of two; returns the largest power of two not greater than it, and returns 0 when the input is 0. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | The largest power of two no greater than the input, or zero for an input of zero. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

### SIMT programming: Split off the largest power-of-two segment

A segmented reduction first takes the largest power-of-two prefix that fits each row. One thread writes the prefix length and the remainder side by side. Row lengths `[0, 8, 15]` give `[(0, 0), (8, 0), (8, 7)]`. Reserve `2 × count` unsigned integers for output.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void split_dyadic_prefix(const unsigned* lengths, unsigned* segments, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned width = asc::std::bit_floor(lengths[i]);
    segments[2 * i] = width;
    segments[2 * i + 1] = lengths[i] - width;
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
