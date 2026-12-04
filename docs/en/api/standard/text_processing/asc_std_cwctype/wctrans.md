# asc::std::wctrans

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

`asc::std::wctrans` looks up a lowercase mapping name for use with towctrans.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
wctrans_t wctrans(const char* property) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `property` | Input | A null-terminated name such as `"toupper"`. Pass the returned descriptor to `towctrans`. |

## Return Value

| Return type | Description |
| --- | --- |
| `wctrans_t` | Returns the corresponding descriptor when the name is supported by the current locale; returns 0 for an unknown name. |

## Constraints

Pass a null-terminated narrow string. Device code recognizes the case-sensitive names `tolower` and `toupper`. Other names return zero. The host looks up the name in its current C locale.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Use a null-terminated array of char. Lookup uses the full conversion name. toupper returns a valid descriptor, while upper returns zero. Also look up tolower, an empty string, and a null pointer. The last two yield zero in this device implementation. The null pointer case is device-specific. Expected output: `[1, 0, 1, 0, 0]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wctrans(__gm__ int* out)
{
    const char upper[] = {'t', 'o', 'u', 'p', 'p', 'e', 'r', '\0'};
    const char shortened[] = {'u', 'p', 'p', 'e', 'r', '\0'};
    out[0] = s::wctrans(upper) != 0;
    out[1] = s::wctrans(shortened) != 0;
    const char empty[] = {'\0'};
    const char alternate[] = {'t', 'o', 'l', 'o', 'w', 'e', 'r', '\0'};
    out[2] = s::wctrans(alternate) != 0;
    out[3] = s::wctrans(empty) != 0;
    out[4] = s::wctrans(nullptr) != 0;
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
