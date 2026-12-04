# CANN_ASC_STL_HAS_TO_ARRAY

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_TO_ARRAY` to find out whether you can convert a built-in array to an `array` with `to_array` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. The flag is 1. A named int[2] selects the lvalue-array overload and a temporary array in braces selects the rvalue overload. Both results own two elements. Expected output: `[4, 5]`.

```cpp
#include <asc/std/version>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_to_array(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_TO_ARRAY
    int cells[]{2, 4};
    auto copied = s::to_array(cells);
    auto temporary = s::to_array({3, 5});
    out[0] = copied[1];
    out[1] = temporary[1];
    #else
    out[0] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
