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

### SIMT programming · compute square roots of finite inputs

The input contains `count` finite floats. Provide separate output and status buffers of the same length. Launch at least `count` threads in one dimension. Each thread processes one value. For a negative value it writes zero and reports `EDOM`.

```cpp
#include <asc/std/cerrno>
#include <asc/std/cstddef>
#include "simt_api/asc_simt.h"

__global__ void sqrt_with_status(const float* input, float* output, int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const float x = input[i];
    if (x < 0.0f) {
        output[i] = 0.0f;
        status[i] = EDOM;
        return;
    }
    output[i] = sqrtf(x);
    status[i] = 0;
}
```

Input `[4, 0, -1]` gives values `[2, 0, 0]` and status codes `[0, 0, 33]`. The status distinguishes a valid zero from a domain error.

## Related APIs

- [API list for this header](asc_std_cerrno.md)
