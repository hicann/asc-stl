# asc::std::wcsrchr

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

`asc::std::wcsrchr` finds the last occurrence of the target character in a wide string.

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
const wchar_t* wcsrchr(const wchar_t* input, wchar_t value) noexcept;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
wchar_t* wcsrchr(wchar_t* input, wchar_t value) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | The address of the first character of the wide string to search, terminated by a null character; the terminating null character also participates in matching. |
| `value` | Input | The wide character whose last occurrence is to be found. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | The address of the first character of the wide string to search, terminated by a null character; the terminating null character also participates in matching. |
| `value` | Input | The wide character whose last occurrence is to be found. |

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

### SIMT · Locate the innermost scope name

Split each terminated four-unit slot at its last dot. The suffix starts at zero when no dot occurs. Use a one-dimensional grid with one thread per row. `[46,65,46,0,65,66,0,0]` gives `[3,0]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void last_scope(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* row = input + 4 * i;
    const auto* last = asc::std::wcsrchr(row, L'.');
    output[i] = last ? static_cast<int>(last - row + 1) : 0;
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
