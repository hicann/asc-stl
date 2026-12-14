# asc::std::iswctype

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

`asc::std::iswctype` tests whether a wide character belongs to the class identified by the descriptor.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
int iswctype(wint_t value, wctype_t descriptor) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The wide character (wint_t) to classify; the value must be representable as a wide character or equal to WEOF, and when it equals WEOF, the result is 0. |
| `descriptor` | Input | The character classification descriptor (wctype_t), obtained from wctype; it specifies the classification category participating in the test (such as letter, digit, or whitespace). |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Nonzero if the character belongs to the requested class. Device code returns zero for nonmembers and WEOF. |

## Constraints

Obtain the class descriptor from `wctype`. For portable use, check that it is nonzero and use it in the same environment and locale where it was obtained. An unknown descriptor yields zero on the device.

## Example

### SIMT · Build a hexadecimal class mask

Use an xdigit descriptor to mark code units accepted by a hexadecimal decoder. One thread per record maps `[48,102,103,65318]` to `[1,1,0,0]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_hex_mask(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto hex = asc::std::wctype("xdigit");
    output[i] = asc::std::iswctype(input[i], hex) != 0;
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
