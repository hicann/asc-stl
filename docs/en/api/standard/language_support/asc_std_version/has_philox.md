# CANN_ASC_STL_HAS_PHILOX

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_PHILOX` to find out whether you can use a counter-based Philox random number engine in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. The flag is 1 for the counter-based Philox engine. Its two predefined types use 32-bit and 64-bit words. The round_count of philox4x32 is ten rounds per transformation. Expected output: `[32, 64, 10]`.

```cpp
#include <asc/std/version>
#include <asc/std/random>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_philox(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_PHILOX
    out[0] = s::philox4x32::word_size;
    out[1] = s::philox4x64::word_size;
    out[2] = s::philox4x32::round_count;
    #else
    out[0] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
