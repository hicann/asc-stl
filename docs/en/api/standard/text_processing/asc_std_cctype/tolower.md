# asc::std::tolower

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

`asc::std::tolower` converts an uppercase letter to the corresponding lowercase letter; it returns the original value when no corresponding conversion exists.

Standard semantics reference: [cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype).

## Function Prototype

```cpp
namespace asc::std {
int tolower(int value) noexcept;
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
| `int` | Maps A–Z to a–z on device. Other inputs, including EOF, are unchanged. |

## Constraints

Pass an int holding EOF or a value representable as unsigned char. Convert a possibly signed char to unsigned char before promotion to int. Preserve EOF when it comes from an input function. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. Both the input and result are int. A and Z convert to a and z. An existing lowercase a is unchanged. The digit 7 keeps its code 55. The last inputs are byte 0xff promoted to int (255) and the end-of-input marker EOF. The first stays 255 and EOF is returned unchanged. Expected output: `[97, 122, 97, 55, 255, 1]`.

```cpp
#include <asc/std/cctype>
#include <stdio.h>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cctype_tolower(__gm__ int* out)
{
    out[0] = static_cast<int>(s::tolower('A'));
    out[1] = static_cast<int>(s::tolower('Z'));
    out[2] = static_cast<int>(s::tolower('a'));
    out[3] = static_cast<int>(s::tolower('7'));
    const int high_byte = static_cast<unsigned char>(0xff);
    out[4] = s::tolower(high_byte);
    out[5] = s::tolower(EOF) == EOF;
}
```


## Related APIs

- [API list for this header](asc_std_cctype.md)
