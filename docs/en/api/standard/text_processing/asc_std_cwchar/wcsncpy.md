# asc::std::wcsncpy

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

`asc::std::wcsncpy` copies a wide string with the specified width and fills according to the standard rules.

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
wchar_t* wcsncpy(wchar_t* destination, const wchar_t* source, size_t count) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `destination` | Output | The destination storage that receives the result. This call executes synchronously and the writes are complete when it returns; the destination storage only needs to remain valid for the duration of the call, and sufficient space must be reserved for the content to be written. |
| `source` | Input | The source data or source object. This call executes synchronously and the reads are complete when it returns; the source storage only needs to remain valid for the duration of the call. |
| `count` | Input | The maximum number of wchar_t elements to write; zeros are padded when the source is shorter, and the terminating null character is not guaranteed when the source length reaches this value. |

## Return Value

| Return type | Description |
| --- | --- |
| `wchar_t *` | Returns the pointer to the start of the destination buffer. |

## Constraints

- Assertions check the pointers required for the operation.
- 18 standard function names and 23 callable signatures: wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset, wcscpy/wcsncpy/wcscat/wcsncat, wcschr/wcsrchr, wcscmp/wcsncmp, wcsspn/wcscspn/wcspbrk/wcsstr/wcslen.
- The 5 search functions include const and mutable pointer overloads.
- Host delegates to the system, and Device is a pure computation implementation.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain-pointer domain.

## Example

### SIMT · Pack a short tag into two units

A full slot may have no terminator. Shorter inputs are zero padded. Consume both output units by length. Use a one-dimensional grid with one thread per row. `[65,0,0,90,89,0]` gives `[65,0,90,89]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void pack_short_tag(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    wchar_t packed[2];
    asc::std::wcsncpy(packed, input + 3 * i, 2);
    output[2 * i] = static_cast<int>(packed[0]);
    output[2 * i + 1] = static_cast<int>(packed[1]);
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
