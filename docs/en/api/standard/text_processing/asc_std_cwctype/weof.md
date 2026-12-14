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

### SIMT · Stop a fixed-width scan on the end marker

Each row has three signed fields, with -1 marking end of wide input. A zero code unit is ordinary data. Count entries preceding the first end marker. One thread per record maps `[65,0,-1,-1,65,66,65,66,67]` to `[2,0,3]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_field_length(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    int length = 0;
    while (length < 3) {
        const auto unit = static_cast<asc::std::wint_t>(input[3 * i + length]);
        if (unit == WEOF) {
            break;
        }
        ++length;
    }
    output[i] = length;
}
```

## Related APIs

- [Header API list](asc_std_cwctype.md)
- [Use of the same name in cwchar](../asc_std_cwchar/weof.md)
