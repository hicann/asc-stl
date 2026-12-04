# asc::std::wint_t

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

Wide-character classification and conversion functions accept a `wint_t` that holds either a character or the end-of-input marker `WEOF`. Case conversion returns `wint_t`, while classification returns `int`.

## Declaration

The Host uses the system type.

```cpp
namespace asc::std {
using wint_t = ::std::wint_t;
}
```

The device uses this declaration.

```cpp
namespace asc::std {
using wint_t = unsigned int;
}
```

## Constraints

For portable classification or conversion, pass a value representable as wchar_t or equal to WEOF. Device code uses fixed C-locale rules. Representing a character in wint_t does not make it a member of a particular class.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. Store the digit 9, the non-ASCII character U+00E9, and WEOF in wint_t objects. Device rules classify 9 as a digit and exclude U+00E9 from the fixed C alphabetic class. The sentinel is preserved across conversion. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wint_t(__gm__ int* out)
{
    const s::wint_t digit = L'9';
    const s::wint_t accented = 0x00e9u;
    const s::wint_t end = WEOF;
    out[0] = s::iswdigit(digit) != 0;
    out[1] = s::iswalpha(accented) != 0;
    out[2] = s::towlower(end) == end;
}
```

## Related APIs

- [Header API list](asc_std_cwctype.md)
- [Use of the same name in cwchar](../asc_std_cwchar/wint_t.md)
