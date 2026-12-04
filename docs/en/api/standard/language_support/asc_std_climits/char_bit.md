# CHAR_BIT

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

Header: `<asc/std/climits>`.

`CHAR_BIT` is the number of bits in one C++ byte. sizeof(char) is always one, and this target has eight bits per byte.

Standard semantics reference: [cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits).

## Declaration

Use `CHAR_BIT` without parentheses. On 950PR the expression has type `int`.

## Constraints

`sizeof` counts bytes. Multiply `sizeof(T)` by `CHAR_BIT` to get the number of bits.

## Example

`out` points to global memory with room for 2 `int` values. CHAR_BIT counts bits per byte. On this target an unsigned char occupies one byte containing eight bits. Expected output in order: `[8, 1]`.

```cpp
#include <asc/std/climits>

extern "C" __global__ __vector__ void example_char_bit(__gm__ int* out)
{
    out[0] = CHAR_BIT;
    out[1] = sizeof(unsigned char);
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
