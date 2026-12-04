# asc::std::towctrans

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

`asc::std::towctrans` applies the descriptor’s case mapping to the supplied wide character.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
wint_t towctrans(wint_t value, wctrans_t descriptor) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The wide character (wint_t) to convert; the value must be representable as a wide character or equal to WEOF, and when it equals WEOF, it is returned unchanged. |
| `descriptor` | Input | The character conversion descriptor (wctrans_t), obtained from wctrans; it specifies the conversion rule used to map the wide character to uppercase or lowercase. |

## Return Value

| Return type | Description |
| --- | --- |
| `wint_t` | Returns the wide character obtained by applying the specified character conversion rule. |

## Constraints

Obtain the mapping descriptor from `wctrans`. For portable use, check that it is nonzero and use it in the same environment and locale where it was obtained. On the device an unknown descriptor leaves `value` unchanged.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. The first argument is a wint_t and the second selects a conversion. toupper changes a to A, and tolower changes Z to z. WEOF falls outside the case-conversion ranges and is preserved. Device code preserves the input for the zero descriptor of an unknown name. Portable code first checks the descriptor. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_towctrans(__gm__ int* out)
{
    const char upper[] = {'t', 'o', 'u', 'p', 'p', 'e', 'r', '\0'};
    const char lower[] = {'t', 'o', 'l', 'o', 'w', 'e', 'r', '\0'};
    const s::wctrans_t up = s::wctrans(upper);
    const s::wctrans_t down = s::wctrans(lower);
    out[0] = s::towctrans(L'a', up) == L'A';
    out[1] = s::towctrans(L'Z', down) == L'z';
    out[2] = s::towctrans(WEOF, up) == WEOF;
    const char missing[] = {'?', '\0'};
    out[3] = s::towctrans(L'A', s::wctrans(missing)) == L'A';
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
