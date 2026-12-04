# CANN_ASC_STL_LIB_*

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

Query the standard feature revision implemented by ASC-STL. The [inventory](../../../../guide/std_feature_test.md) lists requirements, conditions and withheld revisions.

## Declaration

Object-like integer macros use standard year/month values and remain undefined when unsupported. Map __cpp_lib_x to CANN_ASC_STL_LIB_x.

## Constraints

Describes this translation unit's language, compiler and execution configuration, independently of Host std and product releases.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. Check that the revision macro exists and is at least 201907L before using to_array on an int[2]. This implementation writes the revision integer 201907 and the copied second element, 4. Expected output: `[201907, 4]`.

```cpp
#include <asc/std/version>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_feature_test_macros(__gm__ int* out)
{
    #if defined(CANN_ASC_STL_LIB_to_array) && CANN_ASC_STL_LIB_to_array >= 201907L
    int source[]{2, 4};
    auto values = s::to_array(source);
    out[0] = static_cast<int>(CANN_ASC_STL_LIB_to_array);
    out[1] = values[1];
    #else
    out[0] = 0;
    out[1] = 0;
    #endif
}
```

## Related APIs

- [Header API list](asc_std_version.md)

Two of the 18 capability flags change with the language mode in the current device configuration. Both `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` and `CANN_ASC_STL_HAS_FORMAT` are 0 in C++17 and 1 in C++20. The other 16 flags are 1 in both modes.

- [Type, callable and tuple revision macros](type_revision_macros.md)
- [Algorithm, numeric and utility revision macros](algorithm_revision_macros.md)
- [Conditional revision macros](conditional_revision_macros.md)
