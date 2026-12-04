# CANN_ASC_STL_HAS_FORMAT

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_FORMAT` to find out whether you can check format strings at compile time in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 0 in C++17. In C++20 and later it is 1 when the compiler supports `consteval`, as detected through the standard feature macro or the BiSheng keyword check. Test `format_to_n_result` separately.

## Example

Run on one AI Core with space for 1 int value at out in global memory. The flag follows support for immediate validation of format strings. When enabled in C++20, the example checks the format-string type for one int argument. C++17 takes the fallback and still has the formatting result-record type. Both paths store one. Expected output: `[1]`.

```cpp
#include <asc/std/version>
#include <asc/std/format>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_format(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_FORMAT
    using F = s::format_string<int>;
    out[0] = sizeof(F) > 0;
    #else
    out[0] = !CANN_ASC_STL_HAS_FORMAT && CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
