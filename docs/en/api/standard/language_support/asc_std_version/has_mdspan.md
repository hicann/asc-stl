# CANN_ASC_STL_HAS_MDSPAN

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_MDSPAN` to find out whether you can index existing storage in multiple dimensions with `mdspan` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 2 `int` values. The flag is 1. A two-row, two-column mdspan views four consecutive int values without copying them. Its second dimension has extent two. Zero-based element (1, 0) holds 6. Expected output: `[2, 6]`.

```cpp
#include <asc/std/version>
#include <asc/std/mdspan>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_version_has_mdspan(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_MDSPAN
    int cells[]{2, 4, 6, 8};
    s::mdspan<int, s::extents<int, 2, 2>> grid(cells);
    out[0] = grid.extent(1);
    out[1] = grid(1, 0);
    #else
    out[0] = -1;
    #endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
