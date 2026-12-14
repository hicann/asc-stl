# asc::std::iswxdigit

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

`asc::std::iswxdigit` tests whether the input is a hexadecimal digit 0 to 9, a to f, or A to F; returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
int iswxdigit(wint_t value) noexcept;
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
| `int` | On device, returns nonzero for 0–9, A–F, or a–f and zero otherwise, including for WEOF. |

## Constraints

Pass a wide character value as wint_t, or the sentinel WEOF. On the Host an ordinary input must be representable as wchar_t. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT · decode a hexadecimal feature digit

Map valid digits to 0 through 15 and invalid ones to 255. Each item contains 1 wide character value of type `wint_t`. Each thread processes one item under the fixed device C locale. Input code units `[48, 97, 70, 65318, 71]` yield `[0, 10, 15, 255, 255]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_decode_hex_feature(const asc::std::wint_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto unit = input[i];
    if (!asc::std::iswxdigit(unit)) {
        output[i] = 255;
        return;
    }
    output[i] = static_cast<int>(
        asc::std::iswdigit(unit) ? unit - '0' : asc::std::towlower(unit) - 'a' + 10);
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
