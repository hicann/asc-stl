# asc::std::byte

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

`asc::std::byte` defines a single-byte value type without arithmetic meaning.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
enum class byte : unsigned char {};
}
```

## Constraints

byte is a scoped enumeration with unsigned char as its underlying type. Use bitwise operations or call to_integer explicitly to obtain an integer value.

## Example

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. Initialize a byte with 0x21. Its integer value is 33 and its size is one byte. Expected output in order: `[33, 1]`.

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_byte(__gm__ int* out)
{
    s::byte flags{0x21};
    out[0] = s::to_integer<int>(flags);
    out[1] = sizeof(flags);
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
