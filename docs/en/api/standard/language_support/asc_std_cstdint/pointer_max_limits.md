# Pointer integer and maximum-width integer limits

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

Include `<asc/std/cstdint>`.

The INTPTR and UINTPTR macros give the limits of the integer types suitable for round-tripping a void pointer. INTMAX and UINTMAX give the limits of the implementation’s standard maximum-width integer types.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INTPTR_MIN`, `INTPTR_MAX`, `UINTPTR_MAX`, `INTMAX_MIN`, `INTMAX_MAX`, `UINTMAX_MAX`

## Constraints

An integer within the range need not represent a valid address. Recover an original pointer through a suitable round trip of that pointer value.

## Example

The kernel writes 6 integers to `out` in global memory. The first three outputs check the minimum and maximum for intptr_t and the maximum for uintptr_t. The remaining three check the same bounds for intmax_t and uintmax_t. Expected output is `[1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_pointer_max_limits(__gm__ int* out)
{
    out[0] = INTPTR_MIN == s::numeric_limits<s::intptr_t>::lowest();
    out[1] = INTPTR_MAX == s::numeric_limits<s::intptr_t>::max();
    out[2] = UINTPTR_MAX == s::numeric_limits<s::uintptr_t>::max();
    out[3] = INTMAX_MIN == s::numeric_limits<s::intmax_t>::lowest();
    out[4] = INTMAX_MAX == s::numeric_limits<s::intmax_t>::max();
    out[5] = UINTMAX_MAX == s::numeric_limits<s::uintmax_t>::max();
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
