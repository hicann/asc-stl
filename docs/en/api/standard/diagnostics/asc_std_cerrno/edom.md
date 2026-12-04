# EDOM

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

Include `<asc/std/cerrno>` to use the `EDOM` error code in a kernel. An argument is outside the domain of the function, such as a negative input to a real square root.

## Declaration

The device header supplies the fixed value below. On the Host, the platform C library supplies the macro.

```cpp
#define EDOM 33
```

## Constraints

On the device, `EDOM` is the positive int constant 33. A conflicting predefined value is a compile-time error. A kernel can store the constant in a caller-owned status slot. Reading it alone has no side effect. On the Host, interpret the code using the platform’s `<cerrno>`.

## Example

`out` points to global memory with room for 3 `int` values. Check three ints as arguments for a real square root. Both 4 and the domain boundary 0 receive status zero. The kernel explicitly records EDOM for −1, which is outside the domain. Expected output: `[0, 0, 33]`.

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_edom(__gm__ int* out)
{
    int radicand[] = {4, 0, -1};
    for (int i = 0; i < 3; ++i) {
        out[i] = radicand[i] < 0 ? EDOM : 0;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cerrno.md)
