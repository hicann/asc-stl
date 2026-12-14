# Minimum-width integer limit macros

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

These macros give the actual limits of the minimum-width integer aliases. N specifies the minimum width. The selected target types determine their bounds.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INT_LEAST8_MIN`, `INT_LEAST8_MAX`, `UINT_LEAST8_MAX`, `INT_LEAST16_MIN`, `INT_LEAST16_MAX`, `UINT_LEAST16_MAX`, `INT_LEAST32_MIN`, `INT_LEAST32_MAX`, `UINT_LEAST32_MAX`, `INT_LEAST64_MIN`, `INT_LEAST64_MAX`, `UINT_LEAST64_MAX`

## Constraints

Each group provides the signed minimum, signed maximum and unsigned maximum. The unsigned minimum is zero and has no separate UINT…_MIN macro.

## Example

### SIMT programming: Merge compact counters

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Merge nonzero counts from two shards into a `uint_least16_t` result. Check the actual upper limit `UINT_LEAST16_MAX` before adding; saturation works even if the type is wider than 16 bits. Each input pair produces one output. With `M = UINT_LEAST16_MAX`, `[(1,2),(M,0),(M−1,2)]` produces `[3,M,M]`.

```cpp
#include <asc/std/cstdint>

__global__ void merge_sparse_counts(const asc::std::uint_least16_t* count_pairs, asc::std::uint_least16_t* totals, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = count_pairs + 2 * i;
    const auto limit = UINT_LEAST16_MAX;
    totals[i] = pair[1] > limit - pair[0] ? limit : pair[0] + pair[1];
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
