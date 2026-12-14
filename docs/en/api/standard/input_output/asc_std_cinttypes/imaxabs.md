# asc::std::imaxabs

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

Include `<asc/std/cinttypes>`.

`asc::std::imaxabs` takes a signed `intmax_t` value and returns its absolute value as `intmax_t`.

## Function Prototype

```cpp
namespace asc::std {
constexpr intmax_t imaxabs(intmax_t value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The signed `intmax_t` value whose absolute value is required. |

## Return Value

| Return type | Description |
| --- | --- |
| `intmax_t` | Returns the absolute value of a signed integer of the corresponding width. |

## Constraints

The mathematical magnitude must fit intmax_t. On 950PR, exclude or separately handle the most negative value before calling. There is no overflow status return.

## Example

### SIMT programming: match sample positions

When aligning two sets of samples, each thread compares one pair of signed 32-bit x coordinates. Widening before subtraction keeps the absolute difference, at most 4294967295, representable in `asc::std::intmax_t` on 950PR. A distance at most `radius` produces 1, otherwise 0.

The `actual`, `expected` and `match` buffers each hold `count` elements. Launch a one-dimensional grid covering all samples. Extra threads return before reading. For `actual = [-3, 12, 5]`, `expected = [0, 10, 5]` and `radius = 2`, the absolute differences are `[3, 2, 0]` and `match` is `[0, 1, 1]`.

```cpp
#include <asc/std/cinttypes>

__global__ void match_sample_positions(const int* actual, const int* expected, unsigned* match,
                                       unsigned count, unsigned radius)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::intmax_t delta = static_cast<asc::std::intmax_t>(actual[i]) - expected[i];
    match[i] = asc::std::imaxabs(delta) <= radius;
}
```

## Related APIs

- [API list for this header](asc_std_cinttypes.md)
