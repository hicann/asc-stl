# asc::std::size_t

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

Header: `<asc/std/cstddef>`, `<asc/std/cuchar>`, `<asc/std/cwchar>`.

`asc::std::size_t` The unsigned integer result type of sizeof, used to represent object sizes in bytes.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using ::size_t;
} // namespace asc::std
```

This prototype corresponds to the headers: `<asc/std/cstddef>`, `<asc/std/cuchar>`, `<asc/std/cwchar>`.

## Constraints

Check representability before converting wider or signed values. The underlying integer type depends on the target.

## Example

One AI Core writes to `out`, a global buffer with room for at least 1 `int`. sizeof returns an unsigned size in bytes. Dividing the array size by the size of an int produces a size_t count of three elements. Expected output in order: `[3]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_size_t(__gm__ int* out)
{
    int data[3] = {};
    s::size_t count = sizeof(data) / sizeof(data[0]);
    out[0] = static_cast<int>(count);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
