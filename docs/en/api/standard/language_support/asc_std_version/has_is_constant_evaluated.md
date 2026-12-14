# CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED` to find out whether you can detect whether evaluation takes place in a constant expression in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

The value is 1 when the compiler provides reliable constant-evaluation detection. At 0, the fallback cannot reliably distinguish compile-time and runtime evaluation.

## Example

Compute the fixed alignment during constant evaluation and round runtime widths up to even values. Both paths represent alignment to two elements. Inputs [0, 3, 7] produce [0, 4, 8].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
#include <asc/std/type_traits>
#endif

#if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
CANN_ASC_STL_API constexpr unsigned pitch_alignment()
{
    return asc::std::is_constant_evaluated() ? 2u : sizeof(unsigned short);
}
#endif

__global__ void select_has_is_constant_evaluated(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
#if CANN_ASC_STL_HAS_IS_CONSTANT_EVALUATED
    constexpr unsigned alignment = pitch_alignment();
    const unsigned width = static_cast<unsigned>(input[row]);
    output[row] = static_cast<int>((width + alignment - 1) / alignment * alignment);
#else
    output[row] = (input[row] + 1) / 2 * 2;
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
