# CHAR_MIN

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

Include `<asc/std/climits>`.

`CHAR_MIN` is the inclusive lower bound of the integer type `char` on the target. The signedness selected for plain char determines its range.

## Declaration

Use `CHAR_MIN` without parentheses. On 950PR the expression has type `int`.

## Constraints

The range of plain `char` depends on the compilation target and options. Use `signed char` or `unsigned char` when the sign matters.

## Example

### SIMT programming: Compact neighborhood offsets

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Clip signed neighborhood offsets to the range of plain `char` before narrowing. Both buffers have `count` elements. For `[-300,-1,0,300]`, signed eight-bit `char` produces `[-128,-1,0,127]`; unsigned eight-bit `char` produces `[0,0,0,255]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void clip_char_offsets(const int* offsets, char* compact, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int bounded = asc::std::clamp(offsets[i], int(CHAR_MIN), int(CHAR_MAX));
    compact[i] = static_cast<char>(bounded);
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
