# PTRDIFF_MAX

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

Header: `<asc/std/cstdint>`.

`PTRDIFF_MAX` is an integer constant expression for the maximum representable value of `ptrdiff_t`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

`<asc/std/cstdint>` obtains `PTRDIFF_MAX` from the platform `<stdint.h>` header.

## Constraints

Pointer subtraction counts array elements. Even for pointers into the same array, the difference must fit between `PTRDIFF_MIN` and `PTRDIFF_MAX`.

## Example

The kernel writes 2 integers to `out` in global memory. The macro PTRDIFF_MAX supplies the upper bound for ptrdiff_t. The maximum is positive. Adding the minimum gives −1, within the representable range. Expected output: `[1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_ptrdiff_max(__gm__ int* out)
{
    constexpr s::ptrdiff_t high = PTRDIFF_MAX;
    out[0] = high > 0;
    out[1] = high + PTRDIFF_MIN == -1;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
