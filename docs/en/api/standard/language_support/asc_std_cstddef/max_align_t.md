# asc::std::max_align_t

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

`asc::std::max_align_t` A type aligned at least as strictly as every scalar type.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using ::max_align_t;
} // namespace asc::std
```

## Constraints

Types with stricter explicit alignas requirements may need separate handling.

## Example

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. alignof gives the alignment required by a type. The alignment of max_align_t suffices for both int and double, so both checks are true. Expected output in order: `[1, 1]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_max_align_t(__gm__ int* out)
{
    out[0] = alignof(s::max_align_t) >= alignof(int);
    out[1] = alignof(s::max_align_t) >= alignof(double);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
