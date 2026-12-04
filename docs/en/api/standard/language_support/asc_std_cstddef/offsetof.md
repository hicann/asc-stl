# offsetof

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

`offsetof` computes the byte offset of a given member relative to the start address of a standard-layout type object.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
#define offsetof(type, member) __builtin_offsetof(type, member)
```

## Constraints

Use a standard-layout type and a non-static data member other than a bit-field. The result is a size_t constant in bytes. The system header supplies the macro when available.

## Example

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. The macro takes the standard-layout type Pair and a member name. Offsets are in bytes. The first int starts at zero, and the second follows one int later. Expected output in order: `[0, 1]`.

```cpp
#include <asc/std/cstddef>

extern "C" __global__ __vector__ void example_offsetof(__gm__ int* out)
{
    struct Pair { int first; int second; };
    out[0] = offsetof(Pair, first);
    out[1] = offsetof(Pair, second) == sizeof(int);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
