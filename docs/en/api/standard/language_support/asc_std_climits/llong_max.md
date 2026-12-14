# LLONG_MAX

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

`LLONG_MAX` is the inclusive upper bound of the integer type `long long` on the target.

## Declaration

Use `LLONG_MAX` without parentheses. On 950PR the expression has type `long long`.

## Constraints

Compare directly with `LLONG_MAX` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Update saturating counters

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Add three to each event counter, saturating at the signed 64-bit upper bound. Compare with `LLONG_MAX - 3` before adding. `[0,LLONG_MAX-3,LLONG_MAX-2,LLONG_MAX]` produces `[3,LLONG_MAX,LLONG_MAX,LLONG_MAX]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void saturate_counter_updates(const long long* counts, long long* updated, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr long long increment = 3;
    const auto value = counts[i];
    updated[i] = value > LLONG_MAX - increment ? LLONG_MAX : value + increment;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
