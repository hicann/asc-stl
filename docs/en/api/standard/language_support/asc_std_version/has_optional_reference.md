# CANN_ASC_STL_HAS_OPTIONAL_REFERENCE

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_OPTIONAL_REFERENCE` to find out whether you can bind an optional reference to an existing object with `optional<T&>` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

A negative value denotes a missing channel. Bind valid channels by optional reference and add one in place. Missing channels retain the -1 sentinel. Inputs [3, -1, 0] produce [4, -1, 1].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_OPTIONAL_REFERENCE
#include <asc/std/optional>
#endif

__global__ void select_has_optional_reference(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int value = input[row];
#if CANN_ASC_STL_HAS_OPTIONAL_REFERENCE
    auto channel = value >= 0 ? asc::std::optional<int&>{value} : asc::std::optional<int&>{};
    if (channel) {
        ++*channel;
    }
    output[row] = value;
#else
    output[row] = value >= 0 ? value + 1 : value;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
