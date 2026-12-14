# Fast integer limit macros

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

Include `<asc/std/cstdint>`.

These macros describe the ranges of the fast integer aliases. When the implementation selects a wider type, its maximum can exceed the maximum of an exactly N-bit type.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INT_FAST8_MIN`, `INT_FAST8_MAX`, `UINT_FAST8_MAX`, `INT_FAST16_MIN`, `INT_FAST16_MAX`, `UINT_FAST16_MAX`, `INT_FAST32_MIN`, `INT_FAST32_MAX`, `UINT_FAST32_MAX`, `INT_FAST64_MIN`, `INT_FAST64_MAX`, `UINT_FAST64_MAX`

## Constraints

Each group provides the signed minimum, signed maximum and unsigned maximum. The unsigned minimum is zero and has no separate UINT…_MIN macro.

## Example

### SIMT programming: Check whether a score can be doubled

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Mark which `int_fast16_t` scores a subsequent gain operator can safely double. Compare against the target alias’s actual limits before multiplying. For `L = INT_FAST16_MIN` and `H = INT_FAST16_MAX`, `[L,L+1,0,H/2,H/2+1]` produces `[0,0,1,1,0]`. In the tested 950PR toolchain this fast type is 64-bit and `int_least16_t` is 16-bit.

```cpp
#include <asc/std/cstdint>

__global__ void can_shift_scores(const asc::std::int_fast16_t* scores, asc::std::uint8_t* safe, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto score = scores[i];
    safe[i] = score >= INT_FAST16_MIN / 2 && score <= INT_FAST16_MAX / 2;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
