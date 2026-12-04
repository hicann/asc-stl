# asc::std::iswctype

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

`asc::std::iswctype` tests whether a wide character belongs to the class identified by the descriptor.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
int iswctype(wint_t value, wctype_t descriptor) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The wide character (wint_t) to classify; the value must be representable as a wide character or equal to WEOF, and when it equals WEOF, the result is 0. |
| `descriptor` | Input | The character classification descriptor (wctype_t), obtained from wctype; it specifies the classification category participating in the test (such as letter, digit, or whitespace). |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Nonzero if the character belongs to the requested class. Device code returns zero for nonmembers and WEOF. |

## Constraints

Obtain the class descriptor from `wctype`. For portable use, check that it is nonzero and use it in the same environment and locale where it was obtained. An unknown descriptor yields zero on the device.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. Pass a wint_t character code and a wctype_t descriptor. The digit category accepts '0' and rejects both A and the WEOF end marker. With the zero descriptor for an unknown name, device code returns zero. Portable code checks the descriptor before use. Expected output: `[1, 0, 0, 0]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_iswctype(__gm__ int* out)
{
    const char digit[] = {'d', 'i', 'g', 'i', 't', '\0'};
    const s::wctype_t category = s::wctype(digit);
    out[0] = s::iswctype(L'0', category) != 0;
    out[1] = s::iswctype(L'A', category) != 0;
    out[2] = s::iswctype(WEOF, category) != 0;
    const char missing[] = {'?', '\0'};
    out[3] = s::iswctype(L'9', s::wctype(missing)) != 0;
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
