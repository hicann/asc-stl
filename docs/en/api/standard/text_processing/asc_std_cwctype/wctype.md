# asc::std::wctype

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

`asc::std::wctype` looks up a lowercase class name for use with iswctype.

Standard semantics reference: [cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype).

## Function Prototype

```cpp
namespace asc::std {
wctype_t wctype(const char* property) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `property` | Input | A null-terminated name such as `"digit"`. Pass the returned descriptor to `iswctype`. |

## Return Value

| Return type | Description |
| --- | --- |
| `wctype_t` | Returns the corresponding descriptor when the name is supported by the current locale; returns 0 for an unknown name. |

## Constraints

Pass a null-terminated narrow string. Device code recognizes these case-sensitive names: `alnum`, `alpha`, `blank`, `cntrl`, `digit`, `graph`, `lower`, `print`, `punct`, `space`, `upper`, and `xdigit`. Other names return zero. The host looks up the name in its current C locale.

## Example

### SIMT · Select a character policy for a field

Policy 0 selects digits, 1 whitespace, and other values select an unknown name and produce -1. One thread per record maps `[0,52,1,9,1,65,2,65]` to `[1,1,0,-1]`.

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void select_tag_property(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int policy = input[2 * i];
    const char* name = policy == 0 ? "digit" : (policy == 1 ? "space" : "missing");
    const auto property = asc::std::wctype(name);
    output[i] = property ? (asc::std::iswctype(input[2 * i + 1], property) != 0) : -1;
}
```

## Related APIs

- [API list for this header](asc_std_cwctype.md)
