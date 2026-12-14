# asc::std::ranges::greater_equal::is_transparent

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

Header: `<asc/std/functional>`.

`asc::std::ranges::greater_equal::is_transparent` marks that the function object supports transparent calls with heterogeneous argument types.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Declaration

Member of: [`asc::std::ranges::greater_equal`](ranges_greater_equal.md).

```cpp
// Excerpt of the declaration inside asc::std::ranges::greater_equal; the template parameters and other members are provided by the enclosing class.
using is_transparent = void;
```

## Constraints

- Both the specified-type form and the transparent call form are provided.

## Example

### SIMT programming: Generate inclusive lower-bound masks

Constrain the generic entry point with its transparency marker. Combine an int input with a short parameter directly. Apply the function object independently to each sample. Inputs and parameters have absolute values no greater than 32767 in this example.

```cpp
#include <asc/std/functional>

namespace functional_ranges_greater_equal_is_transparent {
template<class Op, class = typename Op::is_transparent>
CANN_ASC_STL_API int apply_mixed(Op op, int value, short parameter)
{
    return static_cast<int>(op(value, parameter));
}

CANN_ASC_STL_API int apply(int x, int y)
{
    return apply_mixed(asc::std::ranges::greater_equal{}, x, static_cast<short>(y));
}
}

__global__ void apply_ranges_greater_equal_is_transparent(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_ranges_greater_equal_is_transparent::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [`asc::std::ranges::greater_equal`](ranges_greater_equal.md)
- [API list for this header](asc_std_functional.md)
