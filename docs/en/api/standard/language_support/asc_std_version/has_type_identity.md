# asc_stl_lib_has_type_identity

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

Include `<asc/std/version>` and test `asc_stl_lib_has_type_identity` to find out whether you can preserve the reference and qualifiers of `T` with `type_identity_t<T>` in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

Use the width to deduce the template argument and convert the threshold to that type. Limit the tile to eight elements, using plain int comparison in the fallback. Inputs [3, 14, 0] produce [3, 8, 0].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if asc_stl_lib_has_type_identity
#include <asc/std/type_traits>
#endif

#if asc_stl_lib_has_type_identity
template <class T>
CANN_ASC_STL_API T capped_width(T width, asc::std::type_identity_t<T> limit)
{
    return width < limit ? width : limit;
}
#endif

__global__ void select_has_type_identity(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
#if asc_stl_lib_has_type_identity
    output[row] = capped_width(input[row], 8u);
#else
    output[row] = input[row] < 8 ? input[row] : 8;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
