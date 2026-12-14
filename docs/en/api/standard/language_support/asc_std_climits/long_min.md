# LONG_MIN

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

`LONG_MIN` is the inclusive lower bound of the integer type `long` on the target.

## Declaration

Use `LONG_MIN` without parentheses. On 950PR the expression has type `long`.

## Constraints

Compare directly with `LONG_MIN` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Find the preceding tick

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. For each timestamp, compute the preceding tick. Saturate at `LONG_MIN` so the kernel never subtracts one from the minimum. `[LONG_MIN,-1,0,1]` produces `[LONG_MIN,-2,-1,0]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void saturate_previous_tick(const long* ticks, long* previous, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long tick = ticks[i];
    previous[i] = (tick == LONG_MIN) ? LONG_MIN : tick - 1;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
