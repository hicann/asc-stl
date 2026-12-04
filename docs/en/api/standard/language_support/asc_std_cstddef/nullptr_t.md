# asc::std::nullptr_t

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

`asc::std::nullptr_t` The type of the null pointer literal nullptr, which converts to a null object pointer or member pointer.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using nullptr_t = decltype(nullptr);
} // namespace asc::std
```

## Constraints

The type itself is distinct from a pointer type. A conversion yields the null value of the target pointer type.

## Example

One AI Core writes to `out`, a global buffer with room for at least 1 `int`. A nullptr_t object holds nullptr and converts to a null int pointer. The comparison is true and writes 1. Expected output in order: `[1]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_nullptr_t(__gm__ int* out)
{
    s::nullptr_t empty = nullptr;
    int* ptr = empty;
    out[0] = ptr == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
