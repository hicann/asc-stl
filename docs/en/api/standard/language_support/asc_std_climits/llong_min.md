# LLONG_MIN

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

`LLONG_MIN` is the inclusive lower bound of the integer type `long long` on the target.

## Declaration

Use `LLONG_MIN` without parentheses. On 950PR the expression has type `long long`.

## Constraints

Compare directly with `LLONG_MIN` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Negate scores

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Reverse the ordering of signed scores by negating each one. This operator saturates the unrepresentable negation of `LLONG_MIN` at `LLONG_MAX`. `[LLONG_MIN,-7,0,42]` produces `[LLONG_MAX,7,0,-42]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void saturate_negated_scores(const long long* scores, long long* reversed, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto score = scores[i];
    reversed[i] = score == LLONG_MIN ? LLONG_MAX : -score;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
