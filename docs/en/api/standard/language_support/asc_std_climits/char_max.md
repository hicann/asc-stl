# CHAR_MAX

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

`CHAR_MAX` is the inclusive upper bound of the integer type `char` on the target. The signedness selected for plain char determines its range.

## Declaration

Use `CHAR_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

The range of plain `char` depends on the compilation target and options. Use `signed char` or `unsigned char` when the sign matters.

## Example

### SIMT programming: Check compact class IDs

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Before compacting nonnegative class IDs to a plain `char` field, use `CHAR_MAX` to mark representable IDs. `ids` and `fits` each hold `count` entries. For `[0,127,128,255,256]` the result is `[1,1,0,0,0]` with signed eight-bit `char` and `[1,1,1,1,0]` with unsigned eight-bit `char`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void mark_compact_ids(const unsigned* ids, unsigned* fits, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    fits[i] = ids[i] <= static_cast<unsigned>(CHAR_MAX);
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
