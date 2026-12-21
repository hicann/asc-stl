# asc::std::wcscspn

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

`asc::std::wcscspn` counts the length of the initial run of characters that do not belong to the given character set.

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
size_t wcscspn(const wchar_t* input, const wchar_t* rejected) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `input` | Input | The string to scan, terminated by a zero wide character. |
| `rejected` | Input | The set of rejected characters, terminated by a zero wide character. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the number of leading consecutive characters that satisfy this interface's matching rule. |

## Constraints

- Assertions check the pointers required for the operation.
- 18 standard function names and 23 callable signatures: wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset, wcscpy/wcsncpy/wcscat/wcsncat, wcschr/wcsrchr, wcscmp/wcsncmp, wcsspn/wcscspn/wcspbrk/wcsstr/wcslen.
- The 5 search functions include const and mutable pointer overloads.
- Host delegates to the system, and Device is a pure computation implementation.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain-pointer domain.

## Example

### SIMT · Measure the prefix of a scoped name

Rows include a terminator. Stop at a dot or colon and return the prefix length for downstream slicing. Use a one-dimensional grid with one thread per row. `[65,58,66,0,65,66,67,0]` gives `[1,3]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void take_scope_name(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = static_cast<int>(asc::std::wcscspn(input + 4 * i, L".:"));
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
