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

Encode a single-digit tile as T followed by its decimal ID. C++20 uses bounded formatting and C++17 writes the digit directly. Report the ASCII value of the second byte. Inputs [0, 3, 9] produce [48, 51, 57].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_FORMAT
#include <asc/std/format>
#endif

__global__ void select_has_format(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int id = input[row];
    char tag[2];
#if CANN_ASC_STL_HAS_FORMAT
    asc::std::format_to_n(tag, 2, "T{}", id);
    output[row] = tag[1];
#else
    tag[0] = 'T';
    tag[1] = static_cast<char>('0' + id);
    output[row] = tag[1];
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
