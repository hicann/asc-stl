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

### SIMT · Choose a case transform per field

Each field holds a policy and a code unit. Apply lowercase for 0, uppercase for 1, and retain the input for an unknown policy. One thread per record maps `[0,65,1,98,2,99]` to `[97,66,99]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void choose_wide_case(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int mode = input[2 * i];
    const char* name = mode == 0 ? "tolower" : (mode == 1 ? "toupper" : "missing");
    const auto transform = asc::std::wctrans(name);
    const auto unit = static_cast<asc::std::wint_t>(input[2 * i + 1]);
    output[i] = static_cast<int>(transform ? asc::std::towctrans(unit, transform) : unit);
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
