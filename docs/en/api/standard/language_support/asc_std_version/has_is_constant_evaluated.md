# CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED` to find out whether you can detect whether evaluation takes place in a constant expression in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 1 when the compiler provides reliable constant-evaluation detection. At 0, the fallback cannot reliably distinguish compile-time and runtime evaluation.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. BiSheng provides constant-evaluation detection, so the flag is 1 here. The constexpr bool is initialized during compilation. The ordinary call used to assign a global-memory element is in a runtime context. The two queries yield true and false. Expected output: `[1, 0]`.

```cpp
#include <asc/std/version>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_is_constant_evaluated(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
    constexpr bool at_compile_time = s::is_constant_evaluated();
    out[0] = at_compile_time;
    out[1] = s::is_constant_evaluated();
    #else
    out[0] = -1;
    out[1] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
