# WEOF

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

WEOF is the wide-character end-of-input or error marker. It can be passed as a wint_t argument to wide classification and case conversion functions.

## Declaration

The header keeps an existing definition of WEOF. Otherwise it supplies this fallback.

```cpp
#define WEOF (static_cast<asc::std::wint_t>(-1))
```

## Constraints

Keep an input result in wint_t and compare it with WEOF. Narrowing first to wchar_t or char can lose the distinction between the sentinel and a character.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. The wide end-of-input marker WEOF differs from the null character. It has no alphabetic classification and remains unchanged under case conversion. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_weof(__gm__ int* out)
{
    const s::wint_t marker = WEOF;
    out[0] = marker != static_cast<s::wint_t>(L'\0');
    out[1] = s::iswalpha(marker) != 0;
    out[2] = s::towupper(marker) == marker;
}
```

## Related APIs

- [Header API list](asc_std_cwctype.md)
- [Use of the same name in cwchar](../asc_std_cwchar/weof.md)
