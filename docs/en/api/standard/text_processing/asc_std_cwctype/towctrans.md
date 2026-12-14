# asc::std::towctrans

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

`asc::std::towctrans` applies the descriptor’s case mapping to the supplied wide character.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
wint_t towctrans(wint_t value, wctrans_t descriptor) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The wide character (wint_t) to convert; the value must be representable as a wide character or equal to WEOF, and when it equals WEOF, it is returned unchanged. |
| `descriptor` | Input | The character conversion descriptor (wctrans_t), obtained from wctrans; it specifies the conversion rule used to map the wide character to uppercase or lowercase. |

## Return Value

| Return type | Description |
| --- | --- |
| `wint_t` | Returns the wide character obtained by applying the specified character conversion rule. |

## Constraints

Obtain the mapping descriptor from `wctrans`. For portable use, check that it is nonzero and use it in the same environment and locale where it was obtained. On the device an unknown descriptor leaves `value` unchanged.

## Example

### SIMT · Fold case before dictionary lookup

Apply the device tolower transform to fold ASCII case before looking up a key. One thread per record maps `[65,90,48,946]` to `[97,122,48,946]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void fold_wide_key(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto fold = asc::std::wctrans("tolower");
    output[i] = static_cast<int>(asc::std::towctrans(input[i], fold));
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
