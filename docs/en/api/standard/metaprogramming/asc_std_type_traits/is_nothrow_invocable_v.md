# asc::std::is_nothrow_invocable_v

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

`asc::std::is_nothrow_invocable_v` determines at compile time whether invocation with the given arguments is possible and does not throw, providing the result as a bool variable template.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following declaration summary uses the `value` of the public trait class to express the equivalent constant value.

```cpp
namespace asc::std {
template<class Fp, class ...Args>
inline constexpr bool is_nothrow_invocable_v = is_nothrow_invocable<Fp, Args...>::value;
} // namespace asc::std
```

## Constraints

- Provides the trait class and the _v helper form.

## Example

### SIMT programming: Invoke a channel-centering policy

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the bias-corrected residual. The type requirement is checked at instantiation.

```cpp
#include <asc/std/type_traits>

namespace traits_is_nothrow_invocable_v {
struct Center { CANN_ASC_STL_API int operator()(int a, int b) const noexcept { return a - b; } };
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    static_assert(asc::std::is_nothrow_invocable_v<Center, T, T>);
    return Center{}(x, y);
}
}

__global__ void run_is_nothrow_invocable_v(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_is_nothrow_invocable_v::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
