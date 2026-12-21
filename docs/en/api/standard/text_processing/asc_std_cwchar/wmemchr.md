# asc::std::wmemchr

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

Header: `<asc/std/cwchar>`.

`asc::std::wmemchr` finds the target wchar_t element within the specified range of wchar_t elements.

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
const wchar_t* wmemchr(const wchar_t* input, wchar_t value, size_t count) noexcept;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
wchar_t* wmemchr(wchar_t* input, wchar_t value, size_t count) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | The address of the first element of the wide character array to search; at least count wide characters must be readable. |
| `value` | Input | The target wide character to find. |
| `count` | Input | The number of wide characters participating in the search. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | The address of the first element of the wide character array to search; at least count wide characters must be readable. |
| `value` | Input | The target wide character to find. |
| `count` | Input | The number of wide characters participating in the search. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `const wchar_t *` | Returns the pointer to the matching position; returns a null pointer when there is no match. |
| Prototype 2 | `wchar_t *` | Returns the pointer to the matching position; returns a null pointer when there is no match. |

## Constraints

- Assertions check the pointers required for the operation.
- 18 standard function names and 23 callable signatures: wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset, wcscpy/wcsncpy/wcscat/wcsncat, wcschr/wcsrchr, wcscmp/wcsncmp, wcsspn/wcscspn/wcspbrk/wcsstr/wcslen.
- The 5 search functions include const and mutable pointer overloads.
- Host delegates to the system, and Device is a pure computation implementation.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain-pointer domain.

## Example

### SIMT · Find the first zero in a fixed-width field

Scan all three code units per row by length, including unterminated rows. Use a one-dimensional grid with one thread per row. `[65,0,66,65,66,67]` gives `[1,-1]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void find_zero_unit(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* row = input + 3 * i;
    const wchar_t* zero = asc::std::wmemchr(row, wchar_t{}, 3);
    output[i] = zero ? static_cast<int>(zero - row) : -1;
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
