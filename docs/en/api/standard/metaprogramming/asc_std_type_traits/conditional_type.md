# asc::std::conditional::type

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

`conditional<B, T, U>::type` is the type selected by the Boolean condition.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

```cpp
// Member declaration of conditional<true, Then, Else>.
using type = Then;
```

```cpp
// Member declaration of conditional<false, Then, Else>.
using type = Else;
```

## Constraints

- The Boolean template argument determines whether `Then` or `Else` is selected; querying the alias itself constructs no object of either type.

## Example

### SIMT programming: Select an accumulator width

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes their sum.

```cpp
#include <asc/std/type_traits>

namespace traits_conditional_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Acc = typename asc::std::conditional<(sizeof(T) < sizeof(int)), int, T>::type;
    return static_cast<Acc>(x) + static_cast<Acc>(y);
}
}

__global__ void run_conditional_type(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_conditional_type::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [`asc::std::conditional`](conditional.md)
- [API list for this header](asc_std_type_traits.md)
