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

### SIMT · Preserve the wide end-of-input marker

Negative inputs indicate the end, and other inputs are wide character values. Store in wint_t and test WEOF before encoding 0 for end, 1 for ASCII or 2 otherwise. One thread per record maps `[-1,0,65,946]` to `[0,1,1,2]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void read_padded_labels(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wint_t unit = input[i] < 0 ? WEOF : static_cast<asc::std::wint_t>(input[i]);
    output[i] = unit == WEOF ? 0 : (unit <= 127 ? 1 : 2);
}
```

## Related APIs

- [Header API list](asc_std_cwctype.md)
- [Use of the same name in cwchar](../asc_std_cwchar/wint_t.md)
