# asc::std::to_chars_result::`operator!=`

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

Header: `<asc/std/charconv>`.

`asc::std::to_chars_result::operator!=` is the logical negation of the equality comparison.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Function Prototype

Member of: [`asc::std::to_chars_result`](to_chars_result.md).

```cpp
// Excerpt of the declaration inside the asc::std::to_chars_result class; template parameters and other members are provided by the enclosing class.
friend constexpr bool operator!=(const to_chars_result&, const to_chars_result&) noexcept;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| Left operand | Input | The conversion result being compared; the comparison does not modify it. |
| Right operand | Input | The conversion result being compared; the comparison does not modify it. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | true when the corresponding equality/ordering comparison expression holds, and false otherwise. |

## Constraints

- The result is the negation of the equality comparison and never throws.

## Example

### SIMT programming: Identify signed keys needing another layout

A downstream layout requires each decimal key to be exactly three characters. A thread formats one signed key and uses `!=` to compare the result with a successful full-slot result. Short fields need padding and long fields need more space. Both are marked 1. Input `[-12, 7, 1234, 100]` gives `[0, 1, 1, 0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void flag_variable_width_keys(const int* keys, unsigned char* needs_layout, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char slot[3];
    const auto actual = asc::std::to_chars(slot, slot + 3, keys[i]);
    const asc::std::to_chars_result expected{slot + 3, asc::std::errc{}};
    needs_layout[i] = actual != expected;
}
```

## Related APIs

- [`asc::std::to_chars_result`](to_chars_result.md)
- [API list for this header](asc_std_charconv.md)
