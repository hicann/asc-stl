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

### SIMT · Reuse a property descriptor across a row

Count alphanumeric units in each three-unit row using a single descriptor. One thread per record maps `[65,49,95,97,50,51]` to `[2,3]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void valid_name_row(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wctype_t key_unit = asc::std::wctype("alnum");
    int accepted = 0;
    for (unsigned j = 0; j < 3; ++j) {
        accepted += asc::std::iswctype(input[3 * i + j], key_unit) != 0;
    }
    output[i] = accepted;
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
