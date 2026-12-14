# asc::std::add_rvalue_reference::type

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

Header: `<asc/std/type_traits>`.

`asc::std::add_rvalue_reference::type` provides the member type computed by the type trait, mapping, or adaptor.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

Member of: [`asc::std::add_rvalue_reference`](add_rvalue_reference.md).

```cpp
// Excerpt of the declaration inside asc::std::add_rvalue_reference; template parameters and other members are provided by the owning class.
using type = add_rvalue_reference_t<T>;
```

## Constraints

- The member `type` is the result computed by the owning trait class. When a reference to `T` can be formed, the result is determined by `T&&` and the reference collapsing rules; lvalue reference inputs still collapse to an lvalue reference, and types for which a reference cannot be formed keep `T`.

## Example

### SIMT programming: Build an access type for a calibration sample

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the bias-corrected residual.

```cpp
#include <asc/std/type_traits>

namespace traits_add_rvalue_reference_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using View = typename asc::std::add_rvalue_reference<T>::type;
    View value = static_cast<T&&>(x);
    return value - y;
}
}

__global__ void run_add_rvalue_reference_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_add_rvalue_reference_type::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [`asc::std::add_rvalue_reference`](add_rvalue_reference.md)
- [API list for this header](asc_std_type_traits.md)
