# SHRT_MIN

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

`SHRT_MIN` is the inclusive lower bound of the integer type `short` on the target.

## Declaration

Use `SHRT_MIN` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `SHRT_MIN` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Mark missing depths

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. In this depth-residual format, `SHRT_MIN` represents a missing observation. Build a mask so downstream statistics can skip missing values. `[-32768,-1,0,300]` produces `[0,1,1,1]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void mark_available_depths(const short* depths, unsigned* valid, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    valid[i] = depths[i] != SHRT_MIN;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
