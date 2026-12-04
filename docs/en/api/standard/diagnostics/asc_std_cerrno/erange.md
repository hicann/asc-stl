# ERANGE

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

Include `<asc/std/cerrno>` to use the `ERANGE` error code in a kernel. A numeric result is outside the representable range.

## Declaration

The device header supplies the fixed value below. On the Host, the platform C library supplies the macro.

```cpp
#define ERANGE 34
```

## Constraints

On the device, `ERANGE` is the positive int constant 34. A conflicting predefined value is a compile-time error. A kernel can store the constant in a caller-owned status slot. Reading it alone has no side effect. On the Host, interpret the code using the platform’s `<cerrno>`.

## Example

Run on one AI Core with room for four ints in global memory at out. Check both bounds before converting to an 8-bit unsigned value. −1 and 256 are out of range; 0 and 255 are valid endpoints. The example explicitly reports ERANGE through its status slots. Expected output: `[34, 0, 0, 34]`.

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_erange(__gm__ int* out)
{
    int samples[] = {-1, 0, 255, 256};
    for (int i = 0; i < 4; ++i) {
        out[i] = (samples[i] < 0 || samples[i] > 255) ? ERANGE : 0;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cerrno.md)
