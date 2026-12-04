# asc::std::ptrdiff_t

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

Header: `<asc/std/cstddef>`.

`asc::std::ptrdiff_t` The signed integer result type of subtracting two pointers into the same array.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using ::ptrdiff_t;
} // namespace asc::std
```

## Constraints

Pointers may refer to elements or the one-past-the-end position of the same array. The difference counts elements and must be representable in ptrdiff_t.

## Example

One AI Core writes to `out`, a global buffer with room for at least 1 `int`. Subtract two int pointers into the same array. ptrdiff_t stores a signed distance in elements, so index 1 minus index 3 is −2. Expected output in order: `[-2]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ptrdiff_t(__gm__ int* out)
{
    int data[4] = {};
    s::ptrdiff_t distance = (data + 1) - (data + 3);
    out[0] = static_cast<int>(distance);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
