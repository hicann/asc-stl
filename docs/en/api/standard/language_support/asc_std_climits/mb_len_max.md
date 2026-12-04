# MB_LEN_MAX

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

Include `<asc/std/climits>`.

`MB_LEN_MAX` is an integral constant giving the largest possible number of bytes in one multibyte character across the locales supported by the implementation. It can be used as an array bound.

## Declaration

Use `MB_LEN_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

A string terminator takes one additional byte.

## Example

`out` points to global memory with room for 2 `int` values. The array reserves room for one multibyte character. The kernel writes its size in bytes and checks that it can hold at least one byte. A string terminator would require an additional byte. The expected 950PR output is `[16, 1]`.

```cpp
#include <asc/std/climits>

extern "C" __global__ __vector__ void example_climits_mb_len_max(__gm__ int* out)
{
    char character[MB_LEN_MAX];
    out[0] = static_cast<int>(sizeof(character));
    out[1] = sizeof(character) >= 1;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
