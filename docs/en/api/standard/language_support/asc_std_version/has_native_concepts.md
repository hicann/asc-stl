# CANN_ASC_STL_HAS_NATIVE_CONCEPTS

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_NATIVE_CONCEPTS` to find out whether you can express template requirements with C++ `concept` syntax in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 0 in C++17. In C++20 and later it is 1 when `__cpp_concepts` is at least `201907L`. Boolean type predicates are also available in C++17.

## Example

Constrain the pitch helper to integer widths. C++20 selects native constrained-template syntax, while C++17 uses a predicate assertion. Both paths produce the same integer pitch. Inputs [3, 0, 7] produce [6, 0, 14].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_NATIVE_CONCEPTS || CANN_ASC_STL_HAS_CONCEPT_PREDICATES
#include <asc/std/concepts>
#endif

#if CANN_ASC_STL_HAS_NATIVE_CONCEPTS
template <asc::std::integral T>
#else
template <class T>
#endif
CANN_ASC_STL_API T guarded_pitch(T width)
{
#if !CANN_ASC_STL_HAS_NATIVE_CONCEPTS && CANN_ASC_STL_HAS_CONCEPT_PREDICATES
    static_assert(asc::std::integral<T>);
#endif
    return width * 2;
}

__global__ void select_has_native_concepts(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    output[row] = guarded_pitch(input[row]);
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
