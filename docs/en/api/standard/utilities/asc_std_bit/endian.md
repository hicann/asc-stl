# asc::std::endian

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

Header: `<asc/std/bit>`.

`asc::std::endian` lists the big-endian, little-endian, and native byte order labels.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Declaration

```cpp
namespace asc::std {
enum class endian;
} // namespace asc::std
```


| Enumerator | Meaning |
| --- | --- |
| `little` | The least significant byte has the lowest address. |
| `big` | The most significant byte has the lowest address. |
| `native` | The order of the current compilation target. |

## Constraints

- `endian::native` equals either `endian::little` or `endian::big`; mixed byte orders are not supported.
- The value of native is selected at compile time. A 950PR kernel is little-endian. Portable code can compare the enumerators to determine the order on its target.

## Example

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. The enumeration takes no arguments. On this little-endian target the least significant byte has the lowest address. Native equals little, and little differs from big. Expected output in order: `[1, 0]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_endian(__gm__ int* out)
{
    out[0] = s::endian::native == s::endian::little;
    out[1] = s::endian::little == s::endian::big;
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
