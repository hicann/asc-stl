# asc::std::iswalnum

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

`asc::std::iswalnum` tests whether the input is a letter or a decimal digit; returns nonzero for a match and zero otherwise.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
int iswalnum(wint_t value) noexcept;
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
| `int` | On device, returns nonzero for decimal digits or uppercase/lowercase English letters and zero otherwise, including for WEOF. |

## Constraints

Pass a wide character value as wint_t, or the sentinel WEOF. On the Host an ordinary input must be representable as wchar_t. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT · validate four-byte feature keys

All four symbols must be ASCII letters or digits. Each item contains 4 wide character values of type `wint_t`. Each thread processes one item under the fixed device C locale. Input code units `[65, 57, 122, 48, 946, 95, 55, 51, 48, 48, 49, 50]` yield `[1, 0, 1]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_valid_feature_keys(const asc::std::wint_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    for (unsigned j = 0; j < 4; ++j) {
        if (!asc::std::iswalnum(input[4 * i + j])) {
            output[i] = 0;
            return;
        }
    }
    output[i] = 1;
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
