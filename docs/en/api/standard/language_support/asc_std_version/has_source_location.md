# CANN_ASC_STL_HAS_SOURCE_LOCATION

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_SOURCE_LOCATION` to find out whether you can read the call site with `source_location::current()` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 1 in C++17 and C++20. A 950PR kernel can read the call-site line number. On the host, test `CANN_ASC_STL_LIB_source_location` separately for the complete revision, including file and function names.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. The subset flag is 1 on device and current() records the call-site line. The second field checks the full revision macro, which is absent on device. The subset does not promise file-name and function-name strings. Expected output: `[1, 0]`.

```cpp
#include <asc/std/version>
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_source_location(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_SOURCE_LOCATION
    constexpr auto pos = s::source_location::current();
    out[0] = pos.line() != 0;
    #if defined(CANN_ASC_STL_LIB_source_location)
    out[1] = 1;
    #else
    out[1] = 0;
    #endif
    #else
    out[0] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
