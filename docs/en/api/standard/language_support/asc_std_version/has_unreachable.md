# CANN_ASC_STL_HAS_UNREACHABLE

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_UNREACHABLE` to find out whether you can mark a point the program never reaches with `unreachable()` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

The low two bits encode a binary tile width: bit zero selects the multiplier and bit one supplies the width bit. The selector is always zero or one, making the default branch unreachable. Inputs [3, 0, 2] produce [6, 0, 2].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_UNREACHABLE
#include <asc/std/utility>
#endif

__global__ void select_has_unreachable(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned bits = static_cast<unsigned>(input[row]);
    const int width = bits & 2u;
#if CANN_ASC_STL_HAS_UNREACHABLE
    switch (bits & 1u) {
    case 0: output[row] = width; break;
    case 1: output[row] = width * 3; break;
    default: asc::std::unreachable();
    }
#else
    output[row] = (bits & 1u) ? width * 3 : width;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
