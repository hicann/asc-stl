# EILSEQ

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

Include `<asc/std/cerrno>` to use the `EILSEQ` error code in a kernel. A character conversion encountered an invalid byte sequence.

## Declaration

The device header supplies the fixed value below. On the Host, the platform C library supplies the macro.

```cpp
#define EILSEQ 84
```

## Constraints

On the device, `EILSEQ` is the positive int constant 84. A conflicting predefined value is a compile-time error. A kernel can store the constant in a caller-owned status slot. Reading it alone has no side effect. On the Host, interpret the code using the platform’s `<cerrno>`.

## Example

`out` points to global memory with room for 2 `int` values. For these two input bytes, 0x41 is a valid single-byte UTF-8 character and 0xff cannot occur in a valid UTF-8 sequence. The example explicitly reports EILSEQ for the latter. Expected output: `[0, 84]`.

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_eilseq(__gm__ int* out)
{
    unsigned char first[] = {0x41, 0xff};
    for (int i = 0; i < 2; ++i) {
        out[i] = first[i] == 0xff ? EILSEQ : 0;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cerrno.md)
