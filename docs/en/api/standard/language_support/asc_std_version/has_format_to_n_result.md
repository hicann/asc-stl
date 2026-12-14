# CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT` to find out whether you can store the output position and full output length in `format_to_n_result` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

A descriptor can hold two diagnostic characters. Given the full text width, store the actual end and full size in format_to_n_result and report how many characters can be published. Inputs [0, 1, 4] produce [0, 1, 2].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT
#include <asc/std/format>
#endif

__global__ void select_has_format_to_n_result(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int total = input[row];
    const int kept = total < 2 ? total : 2;
#if CANN_ASC_STL_HAS_FORMAT_TO_N_RESULT
    char field[2];
    asc::std::format_to_n_result<char*> result{field + kept, total};
    output[row] = static_cast<int>(result.out - field);
#else
    output[row] = kept;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
