# CANN_ASC_STL_HAS_EXPECTED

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_EXPECTED` to find out whether you can store either a value or an error in `expected<T, E>` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

Validate channel widths. Report the byte count for int storage on success and -1 for an invalid negative width. Inputs [2, -3, 0] produce [8, -1, 0].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_EXPECTED
#include <asc/std/expected>
#endif

__global__ void select_has_expected(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int width = input[row];
#if CANN_ASC_STL_HAS_EXPECTED
    const auto bytes = width < 0 ? asc::std::expected<int, int>(asc::std::unexpect, width)
                               : asc::std::expected<int, int>(width * 4);
    output[row] = bytes.value_or(-1);
#else
    output[row] = width < 0 ? -1 : width * 4;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
