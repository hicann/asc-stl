# asc::std::is_member_function_pointer_v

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

`asc::std::is_member_function_pointer_v` determines member function pointer types at compile time, providing the result as a bool variable template.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following declaration summary uses the `value` of the public trait class to express the equivalent constant value.

```cpp
namespace asc::std {
template<class T>
inline constexpr bool is_member_function_pointer_v = is_member_function_pointer<T>::value;
} // namespace asc::std
```

## Constraints

- Provides the trait class and its corresponding _v helper form.

## Example

### SIMT programming: Select calibration data through a member pointer

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the bias-corrected residual. The type requirement is checked at instantiation.

```cpp
#include <asc/std/type_traits>

namespace traits_is_member_function_pointer_v {
struct Channel { int bias; CANN_ASC_STL_API int center(int v) const { return v - bias; } };
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    constexpr auto field = &Channel::center;
    static_assert(asc::std::is_member_function_pointer_v<decltype(field)>);
    const Channel ch{y};
    return (ch.*field)(x);
}
}

__global__ void run_is_member_function_pointer_v(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_is_member_function_pointer_v::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
