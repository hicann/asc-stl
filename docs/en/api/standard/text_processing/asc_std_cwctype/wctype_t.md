# asc::std::wctype_t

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

`asc::std::wctype_t` stores a wide-character classification descriptor returned by wctype.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Declaration

The host uses the type from its standard library.

```cpp
namespace asc::std {
using wctype_t = ::std::wctype_t;
}
```

Device code uses `unsigned int`.

```cpp
namespace asc::std {
using wctype_t = unsigned int;
}
```

## Constraints

Store the descriptor returned by `wctype`. Check for a successful lookup before passing it to `iswctype` in the same environment and locale. On the device its representation is integral, but code should use a named lookup instead of a numeric literal.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. A wctype_t stores the descriptor for a named category. The digit descriptor accepts the final decimal digit '9' and rejects the adjacent colon. The unknown name gives zero. Check the result before applying it. Expected output: `[1, 1, 0, 1]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wctype_t(__gm__ int* out)
{
    const char digit[] = {'d', 'i', 'g', 'i', 't', '\0'};
    s::wctype_t category = s::wctype(digit);
    out[0] = category != 0;
    out[1] = s::iswctype(L'9', category) != 0;
    out[2] = s::iswctype(L':', category) != 0;
    const char missing[] = {'?', '\0'};
    out[3] = s::wctype(missing) == 0;
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
