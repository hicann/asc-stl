# asc::std::wctrans_t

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

`asc::std::wctrans_t` stores a wide-character mapping descriptor returned by wctrans.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Declaration

The host uses the type from its standard library.

```cpp
namespace asc::std {
using wctrans_t = ::std::wctrans_t;
}
```

Device code uses `unsigned int`.

```cpp
namespace asc::std {
using wctrans_t = unsigned int;
}
```

## Constraints

Store the descriptor returned by `wctrans`. Check for a successful lookup before using it with `towctrans` in the same environment and locale. Its system-library type on the host need not be an integer.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. A wctrans_t holds the operation descriptor accepted by towctrans. The toupper operation converts z to Z and preserves the question mark. The unknown name gives zero. Check the result before applying it. Expected output: `[1, 1, 1, 1]`.

```cpp
#include <asc/std/cwctype>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cwctype_wctrans_t(__gm__ int* out)
{
    const char upper[] = {'t', 'o', 'u', 'p', 'p', 'e', 'r', '\0'};
    s::wctrans_t operation = s::wctrans(upper);
    out[0] = operation != 0;
    out[1] = s::towctrans(L'z', operation) == L'Z';
    out[2] = s::towctrans(L'?', operation) == L'?';
    const char missing[] = {'?', '\0'};
    out[3] = s::wctrans(missing) == 0;
}
```


## Related APIs

- [API list for this header](asc_std_cwctype.md)
