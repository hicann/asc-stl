# asc::std::void_t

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

`void_t<Types...>` yields `void` when all listed types are valid, and is used for C++17 detection-style constraints.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

```cpp
namespace asc::std {
template<class... Types>
using void_t = void;
}
```

## Constraints

- Every template argument must be a valid type; when substitution succeeds the result is always `void`, which can be used to detect whether dependent types or expressions are valid.

## Example

### SIMT programming: Detect a descriptor component type

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the bias-corrected residual.

```cpp
#include <asc/std/type_traits>

namespace traits_void_t {
struct Channel { using value_type = int; };
template<class T, class ChannelType = Channel, class = asc::std::void_t<typename ChannelType::value_type>>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    typename ChannelType::value_type residual = x - y;
    return residual;
}
}

__global__ void run_void_t(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_void_t::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
