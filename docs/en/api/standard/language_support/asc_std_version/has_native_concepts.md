# CANN_ASC_STL_HAS_NATIVE_CONCEPTS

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` to find out whether you can express template requirements with C++ `concept` syntax in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 0 in C++17. In C++20 and later it is 1 when `__cpp_concepts` is at least `201907L`. Boolean type predicates are also available in C++17.

## Example

Run on one AI Core with space for 1 int value at out in global memory. C++20 with native concept support takes the first branch. C++17 takes the Boolean-predicate branch. Both compare int with int and yield one. Expected output: `[1]`.

```cpp
#include <asc/std/version>
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_native_concepts(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_NATIVE_CONCEPTS
    out[0] = s::same_as<int, int>;
    #else
    out[0] = CANN_ASC_STL_HAS_CONCEPT_PREDICATES && s::same_as<int, int>;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
