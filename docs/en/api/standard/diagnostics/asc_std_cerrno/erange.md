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

### SIMT programming · pack pixel values into eight bits

The input holds `count` integer pixel values. Allocate one output byte and one integer status slot per pixel. Launch at least `count` threads in one dimension. Each thread uses `asc::std::clamp` to limit one pixel to `[0, 255]` and records `ERANGE` when the value changes.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cerrno>
#include <asc/std/cstddef>

__global__ void pack_u8(const int* input, unsigned char* output, int* status, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int x = input[i];
    const int clipped = asc::std::clamp(x, 0, 255);
    output[i] = static_cast<unsigned char>(clipped);
    status[i] = x == clipped ? 0 : ERANGE;
}
```

Input `[-1, 0, 255, 256]` gives pixels `[0, 0, 255, 255]` and status codes `[34, 0, 0, 34]`. Both endpoints are exactly representable.

## Related APIs

- [API list for this header](asc_std_cerrno.md)
