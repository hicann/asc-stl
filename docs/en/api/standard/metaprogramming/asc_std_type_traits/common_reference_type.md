# asc::std::common_reference::type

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

`asc::std::common_reference::type` provides the member type computed by the type trait, mapping, or adaptor.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

When `common_reference<Types...>` can resolve a type under the common reference rules, the member `type` is provided. Query it through the owning trait class:

```cpp
using reference_type = typename asc::std::common_reference<int&, const int&>::type;
```

## Constraints

- When no common reference type is available, `type` is not provided and must not be unconditionally written as one of the input types. For the exact decision order, see [common_reference](common_reference.md).

## Example

### SIMT programming: Read a lower bound through a common reference

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the smaller candidate.

```cpp
#include <asc/std/type_traits>

namespace traits_common_reference_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Ref = typename asc::std::common_reference<T&, const T&>::type;
    Ref lo = x < y ? x : y;
    return lo;
}
}

__global__ void run_common_reference_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_common_reference_type::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [`asc::std::common_reference`](common_reference.md)
- [API list for this header](asc_std_type_traits.md)
