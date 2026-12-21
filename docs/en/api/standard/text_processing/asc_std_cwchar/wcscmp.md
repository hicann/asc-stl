# asc::std::wcscmp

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

`asc::std::wcscmp` compares two wide strings in character order.

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
int wcscmp(const wchar_t* left, const wchar_t* right) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The address of the first character of the left wide string in the comparison, terminated by a null character. |
| `right` | Input | The address of the first character of the right wide string in the comparison, terminated by a null character. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns a comparison result less than, equal to, or greater than zero, indicating that the left sequence is less than, equal to, or greater than the right sequence, respectively. |

## Constraints

- Assertions check the pointers required for the operation.
- 18 standard function names and 23 callable signatures: wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset, wcscpy/wcsncpy/wcscat/wcsncat, wcschr/wcsrchr, wcscmp/wcsncmp, wcsspn/wcscspn/wcspbrk/wcsstr/wcslen.
- The 5 search functions include const and mutable pointer overloads.
- Host delegates to the system, and Device is a pure computation implementation.
- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain-pointer domain.

## Example

### SIMT · Compare null-terminated axis tags

Each row holds two three-unit slots, both terminated. Normalize their comparison to -1, 0 or 1. Use a one-dimensional grid with one thread per row. `[65,66,0,65,67,0,90,0,0,65,0,0]` gives `[-1,1]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void sort_axis_tags(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* pair = input + 6 * i;
    const int order = asc::std::wcscmp(pair, pair + 3);
    output[i] = (order > 0) - (order < 0);
}
```

### SIMD · Select a channel transfer using a wide tag

Each 16-integer row holds an axis tag in word zero and a payload in words 8 through 15. Compare the tag with X in the control section and transfer the eight matching integers. Align both buffers to 32 bytes and use one vector core per row.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_matching_axis(__gm__ int* records, __gm__ int* out, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const wchar_t tag[2] = {static_cast<wchar_t>(records[16 * row]), 0};
    const wchar_t x_axis[2] = {L'X', 0};
    if (asc::std::wcscmp(tag, x_axis) != 0) {
        return;
    }
    __ubuf__ int local[8];
    asc_copy_gm2ub(local, records + 16 * row + 8, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(out + 8 * row, local, sizeof(local));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
