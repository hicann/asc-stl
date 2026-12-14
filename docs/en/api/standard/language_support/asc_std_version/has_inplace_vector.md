# CANN_ASC_STL_HAS_INPLACE_VECTOR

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_INPLACE_VECTOR` to find out whether you can store elements inside a fixed-capacity `inplace_vector` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

Each row can contribute a positive-width task. Collect it into inline storage when supported and report the number of queued jobs. Inputs [0, 3, -1] produce [0, 1, 0].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_INPLACE_VECTOR
#include <asc/std/inplace_vector>
#endif

__global__ void select_has_inplace_vector(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int width = input[row];
#if CANN_ASC_STL_HAS_INPLACE_VECTOR
    asc::std::inplace_vector<int, 1> pending;
    if (width > 0) {
        pending.unchecked_push_back(width);
    }
    output[row] = static_cast<int>(pending.size());
#else
    output[row] = width > 0;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
