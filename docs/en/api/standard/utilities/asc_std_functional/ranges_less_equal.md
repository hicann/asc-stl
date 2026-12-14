# asc::std::ranges::less_equal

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

`asc::std::ranges::less_equal` wraps the comparison denoted by its name into a callable object.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Declaration

```cpp
namespace asc::std::ranges {
struct less_equal;
} // namespace asc::std::ranges
```

## Constraints

- Both the specified-type form and the transparent call form are provided.

## Example

### SIMT programming: Generate inclusive upper-bound masks

Apply the function object independently to each sample. Inputs and parameters have absolute values no greater than 32767 in this example.

```cpp
#include <asc/std/functional>

namespace functional_ranges_less_equal {
CANN_ASC_STL_API int apply(int x, int y)
{
    const asc::std::ranges::less_equal operation{};
    return operation(x, y);
}
}

__global__ void apply_ranges_less_equal(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_ranges_less_equal::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
