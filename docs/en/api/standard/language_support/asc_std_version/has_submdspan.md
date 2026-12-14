# CANN_ASC_STL_HAS_SUBMDSPAN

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_SUBMDSPAN` to find out whether you can select a slice of a multidimensional view with `submdspan` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

Treat the raw and padded widths as two metadata rows and slice the second row to publish the padded pitch. Inputs [3, 0, 7] produce [4, 1, 8].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SUBMDSPAN
#include <asc/std/mdspan>
#endif

__global__ void select_has_submdspan(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int layout[] = {input[row], input[row] + 1};
#if CANN_ASC_STL_HAS_SUBMDSPAN
    const asc::std::mdspan<const int, asc::std::extents<int, 2, 1>> desc(layout);
    const auto halo = asc::std::submdspan(desc, 1, asc::std::full_extent);
    output[row] = halo(0);
#else
    output[row] = layout[1];
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
