# asc::std::unwrap_reference::type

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

`asc::std::unwrap_reference::type` provides the member type computed by this type trait, mapping, or adapter.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Declaration

Member of: [`asc::std::unwrap_reference`](unwrap_reference.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside asc::std::unwrap_reference; the template parameters and other members are provided by the enclosing class.
using type = T;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside asc::std::unwrap_reference; the template parameters and other members are provided by the enclosing class.
using type = T&;
```

## Constraints

- Standard callable objects and pointer-to-member forms are supported.

## Example

### SIMT programming: Borrow local calibration state

The wrapper borrows data local to the current thread. The referent lives for every use of the wrapper.

```cpp
#include <asc/std/functional>

namespace functional_unwrap_reference_type {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto state = asc::std::ref(x);
    using Access = typename asc::std::unwrap_reference<asc::std::reference_wrapper<int>>::type;
    Access accumulator = state.get();
    accumulator += y;
    return x;
}
}

__global__ void apply_unwrap_reference_type(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_unwrap_reference_type::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [`asc::std::unwrap_reference`](unwrap_reference.md)
- [API list for this header](asc_std_functional.md)
