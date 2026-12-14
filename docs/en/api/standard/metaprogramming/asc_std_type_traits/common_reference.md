# asc::std::common_reference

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

`asc::std::common_reference` computes the reference type commonly usable by a group of types.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

```cpp
namespace asc::std {
template<class... Types>
struct common_reference;
} // namespace asc::std
```

## Constraints

- Under the common reference rules, the reference common type, a customized `basic_common_reference`, the conditional expression, and `common_type` are tried in order. The multi-argument form merges recursively; when no suitable result exists, `type` is not provided.

## Example

### SIMT programming: Read a lower bound through a common reference

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the smaller candidate.

```cpp
#include <asc/std/type_traits>

namespace traits_common_reference {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Ref = typename asc::std::common_reference<T&, const T&>::type;
    Ref lo = x < y ? x : y;
    return lo;
}
}

__global__ void run_common_reference(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_common_reference::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
