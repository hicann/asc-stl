# asc::std::bit_width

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

`asc::std::bit_width` returns the number of significant bits required to represent the unsigned input.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int bit_width(T value) noexcept;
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
| `value` | Input | The unsigned integer value to be measured; returns the number of significant bits of its representation (returns 0 when the value is 0). |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns the number of significant bits required to represent the unsigned input. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

### SIMT programming: Choose the width of packed indices

Each thread chooses the number of bits needed to encode bin indices for one histogram. The largest index is `bins - 1`. An empty histogram is handled before subtraction. A single bin has a constant index of zero and needs no index bits. Bin counts `[0, 1, 8, 9]` give widths `[0, 0, 3, 4]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void choose_index_width(const unsigned* bin_counts, int* widths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned bins = bin_counts[i];
    widths[i] = bins == 0 ? 0 : asc::std::bit_width(bins - 1);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)

[Complete usage example](../../../../../../examples/standard/bit_flags/README_en.md).
