# asc::std::add_rvalue_reference_t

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

`asc::std::add_rvalue_reference_t` yields the type obtained by adding the qualification, reference, or pointer indicated by the name, providing the result as a type alias.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following expresses the equivalent type of this alias through the public trait class, without relying on internal implementation helper names.

```cpp
namespace asc::std {
template<class T>
using add_rvalue_reference_t = typename add_rvalue_reference<T>::type;
} // namespace asc::std
```

## Constraints

- This helper form uses the same type preconditions and decision rules as [`asc::std::add_rvalue_reference`](add_rvalue_reference.md); the result corresponds to the `type` of the trait class.

## Example

### SIMT programming: Build an access type for a calibration sample

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the bias-corrected residual.

```cpp
#include <asc/std/type_traits>

namespace traits_add_rvalue_reference_t {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using View = asc::std::add_rvalue_reference_t<T>;
    View value = static_cast<T&&>(x);
    return value - y;
}
}

__global__ void run_add_rvalue_reference_t(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_add_rvalue_reference_t::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
