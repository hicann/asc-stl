# asc::std::to_chars_result::`operator==`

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

`asc::std::to_chars_result::operator==` compares two conversion results member by member: true when both the pointer and the error code are equal.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Function Prototype

Member of: [`asc::std::to_chars_result`](to_chars_result.md).

```cpp
// Excerpt of the declaration inside the asc::std::to_chars_result class; template parameters and other members are provided by the enclosing class.
friend constexpr bool operator==(const to_chars_result&, const to_chars_result&) noexcept;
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

- Compares the two members, pointer and error code; this is a non-member friend defined inside the class, found via ADL, and is not called in the object.operator form.

## Example

### SIMT programming: Mark keys that exactly fill their two-character slots

Each thread formats one unsigned key. A reference result holds the end of that same two-character slot and a success code. Matching both fields identifies keys that fill the slot exactly. Keys `[7, 42, 100]` produce `[0, 1, 0]`. The failed conversion of 100 also points at the end but has a different error code.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void mark_exact_key_width(const unsigned* keys, unsigned char* exact, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char slot[2];
    const auto actual = asc::std::to_chars(slot, slot + 2, keys[i]);
    const asc::std::to_chars_result full{slot + 2, asc::std::errc{}};
    exact[i] = actual == full;
}
```

## Related APIs

- [`asc::std::to_chars_result`](to_chars_result.md)
- [API list for this header](asc_std_charconv.md)
