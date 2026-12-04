# asc::std::towlower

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

Header: `<asc/std/cwctype>`.

`asc::std::towlower` converts an uppercase letter to the corresponding lowercase letter; returns the original value when there is no corresponding conversion.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
wint_t towlower(wint_t value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | A wide character expressed as `wint_t`, or the end-of-input marker `WEOF`. |

## Return Value

| Return type | Description |
| --- | --- |
| `wint_t` | Maps A–Z to a–z on device. Other inputs, including WEOF, are unchanged. |

## Constraints

Pass a wide character value as wint_t, or the sentinel WEOF. On the Host an ordinary input must be representable as wchar_t. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. Both the input and result are wint_t. A and Z convert to a and z. An existing lowercase a is unchanged. The digit 7 keeps its code 55. WEOF is returned unchanged, so the last comparison is true. The extra input is the valid non-ASCII wide character U+00C9. The device leaves that wide character unchanged. Expected output: `[97, 122, 97, 55, 1, 1]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_towlower(__gm__ int* out)
{
    out[0] = static_cast<int>(s::towlower(L'A'));
    out[1] = static_cast<int>(s::towlower(L'Z'));
    out[2] = static_cast<int>(s::towlower(L'a'));
    out[3] = static_cast<int>(s::towlower(L'7'));
    out[4] = s::towlower(WEOF) == WEOF;
    out[5] = s::towlower(0xc9u) == 0xc9u;
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
