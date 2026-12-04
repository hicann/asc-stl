# Conditional revision macros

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

Each macro reports the standard revision implemented for one feature. Compare its year and month with the minimum revision your code requires.

## Declaration

These macros take no arguments. A defined macro expands to a long integer constant with an L suffix.

| Output index | Public macro | Revision | Feature header | What it covers | Definition condition |
| --- | --- | --- | --- | --- | --- |
| 0 | `CANN_ASC_STL_LIB_launder` | `201606L` | `<asc/std/new>` | Compiler object-lifetime/pointer optimization barrier | __builtin_launder (or the GCC path) |
| 1 | `CANN_ASC_STL_LIB_addressof_constexpr` | `201603L` | `<asc/std/memory>` | Constant true address, bypassing overloaded operator& | __builtin_addressof (or the GCC path) |
| 2 | `CANN_ASC_STL_LIB_bit_cast` | `201806L` | `<asc/std/bit>` | Equal size, trivial-copy constraints, constant evaluation, nondefault-constructible destination | constexpr bit_cast builtin; absent for memcpy fallback |
| 3 | `CANN_ASC_STL_LIB_has_unique_object_representations` | `201606L` | `<asc/std/type_traits>` | Complete object-representation query and variable template | Compiler __has_unique_object_representations builtin |
| 4 | `CANN_ASC_STL_LIB_is_aggregate` | `201703L` | `<asc/std/type_traits>` | Aggregate query and variable template | Compiler __is_aggregate builtin |
| 5 | `CANN_ASC_STL_LIB_is_final` | `201402L` | `<asc/std/type_traits>` | final class query and variable template | Compiler __is_final builtin |
| 6 | `CANN_ASC_STL_LIB_is_constant_evaluated` | `201811L` | `<asc/std/type_traits>` | Distinguish manifest constant evaluation from runtime evaluation | Reliable is_constant_evaluated builtin; absent otherwise |
| 7 | `CANN_ASC_STL_LIB_source_location` | `201907L` | `<asc/std/source_location>` | Immediate current, default/copy construction and four observers | Host C++20 with consteval and call-site builtins; absent in C++17/Device |

## Constraints

Test whether the macro is defined before reading its revision. On device, `CANN_ASC_STL_HAS_SOURCE_LOCATION` is 1 and line and column queries are available. The full revision also requires string observers, so the device leaves `CANN_ASC_STL_LIB_source_location` undefined.

## Example

Run on one AI Core with global memory for at least 8 int values at `out`. Each slot receives the revision in the order listed above. A missing macro writes zero. Expected on Ascend 950 in both C++17 and C++20: `[201606, 201603, 201806, 201606, 201703, 201402, 201811, 0]`.

```cpp
#include <asc/std/version>

extern "C" __global__ __vector__ void example_version_conditional_revision_macros(__gm__ int* out)
{
#if defined(CANN_ASC_STL_LIB_launder)
    out[0] = static_cast<int>(CANN_ASC_STL_LIB_launder);
#else
    out[0] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_addressof_constexpr)
    out[1] = static_cast<int>(CANN_ASC_STL_LIB_addressof_constexpr);
#else
    out[1] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_bit_cast)
    out[2] = static_cast<int>(CANN_ASC_STL_LIB_bit_cast);
#else
    out[2] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_has_unique_object_representations)
    out[3] = static_cast<int>(CANN_ASC_STL_LIB_has_unique_object_representations);
#else
    out[3] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_is_aggregate)
    out[4] = static_cast<int>(CANN_ASC_STL_LIB_is_aggregate);
#else
    out[4] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_is_final)
    out[5] = static_cast<int>(CANN_ASC_STL_LIB_is_final);
#else
    out[5] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_is_constant_evaluated)
    out[6] = static_cast<int>(CANN_ASC_STL_LIB_is_constant_evaluated);
#else
    out[6] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_source_location)
    out[7] = static_cast<int>(CANN_ASC_STL_LIB_source_location);
#else
    out[7] = 0;
#endif
}
```

## Related APIs

- [Using revision macros](feature_test_macros.md)
- [Header API list](asc_std_version.md)
