# asc::std::make_unsigned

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

`asc::std::make_unsigned` yields the type that preserves the width rules and adjusts integer signedness.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

```cpp
namespace asc::std {
template<class T> struct make_unsigned;
} // namespace asc::std
```

## Constraints

- `T` must be an integral or enumeration type other than `bool`, and an unsigned result type of the corresponding width must exist; floating-point, pointer, or `void` types must not be used.
- The conversion keeps the `const` and `volatile` qualification of the input type; it changes the type and does not perform a value conversion.

## Example

### SIMT programming: Extract unsigned channel masks

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the intersected masks.

```cpp
#include <asc/std/type_traits>

namespace traits_make_unsigned {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Code = typename asc::std::make_unsigned<int>::type;
    const Code block = static_cast<Code>(x);
    return block & static_cast<Code>(y);
}
}

__global__ void run_make_unsigned(const unsigned* left, const unsigned* right,
                          unsigned* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_make_unsigned::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
