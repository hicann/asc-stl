# asc::std::iswblank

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

`asc::std::iswblank` tests whether the input is a horizontal whitespace character (space and tab under the C locale); returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
int iswblank(wint_t value) noexcept;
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
| `int` | On device, returns nonzero for space and horizontal tab and zero otherwise, including for WEOF. |

## Constraints

Pass a wide character value as wint_t, or the sentinel WEOF. On the Host an ordinary input must be representable as wchar_t. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. The device uses the C locale and takes a wint_t value. Space and horizontal tab provide horizontal spacing. Newline is whitespace but fails this particular check. The WEOF input marks the end of input and yields false. The extra input is the valid non-ASCII wide character U+00A0. The fixed device C locale returns zero for it. Expected output: `[1, 1, 0, 0, 0]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_iswblank(__gm__ int* out)
{
    out[0] = s::iswblank(L' ') != 0;
    out[1] = s::iswblank(L'\t') != 0;
    out[2] = s::iswblank(L'\n') != 0;
    out[3] = s::iswblank(WEOF) != 0;
    out[4] = s::iswblank(0xa0u) != 0;
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
