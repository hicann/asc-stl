# asc::std::isxdigit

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

Header: `<asc/std/cctype>`.

`asc::std::isxdigit` determines whether the input is a hexadecimal digit 0 through 9, a through f, or A through F; it returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype).

## Function Prototype

```cpp
namespace asc::std {
int isxdigit(int value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | An `int` holding an unsigned byte value or the end-of-input marker `EOF`. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | On device, returns nonzero for 0–9, A–F, or a–f and zero otherwise, including for EOF. |

## Constraints

Pass an int holding EOF or a value representable as unsigned char. Convert a possibly signed char to unsigned char before promotion to int. Preserve EOF when it comes from an input function. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. The function takes an int code representable by unsigned char. A hexadecimal digit is in 0–9, A–F, or a–f. G lies beyond the alphabetic limit. The last inputs are byte 0xff promoted to int (255) and the end-of-input marker EOF. Neither is a member of this class. Expected output: `[1, 1, 1, 0, 0, 0]`.

```cpp
#include <asc/std/cctype>
#include <stdio.h>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cctype_isxdigit(__gm__ int* out)
{
    out[0] = s::isxdigit('9') != 0;
    out[1] = s::isxdigit('F') != 0;
    out[2] = s::isxdigit('f') != 0;
    out[3] = s::isxdigit('G') != 0;
    const int high_byte = static_cast<unsigned char>(0xff);
    out[4] = s::isxdigit(high_byte) != 0;
    out[5] = s::isxdigit(EOF) != 0;
}
```


## Related APIs

- [API list for this header](asc_std_cctype.md)
