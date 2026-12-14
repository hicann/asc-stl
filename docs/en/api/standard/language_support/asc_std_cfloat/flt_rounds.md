# FLT_ROUNDS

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

Include `<asc/std/cfloat>`.

`FLT_ROUNDS` reports how floating-point addition rounds, as an int. Values 0, 1, 2 and 3 indicate rounding toward zero, to nearest, toward positive infinity and toward negative infinity, respectively. A value of −1 means indeterminate.

## Declaration

Use `FLT_ROUNDS` without parentheses. On 950PR the expression has type `int`.

## Constraints

The platform may obtain the mode through a compiler builtin. Read the macro where the mode is needed. Its value need not be a constant expression.

## Example

### SIMD programming: Select a quantization rounding correction table

Each group contains two tables of eight integers. The first holds the correction coefficients for rounding to nearest. The second is the fallback for other or unknown rounding directions. Each vector core uses `FLT_ROUNDS` to choose a table and copies its 32 bytes through UB to GM for the next stage. Align both GM buffers to 32 bytes and launch one core per group. On the tested 950PR configuration, `FLT_ROUNDS` is `1` and the output equals the first table.

```cpp
#include <asc/std/cfloat>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_rounding_table(__gm__ int* tables, __gm__ int* output, unsigned groups)
{
    asc_init();
    const unsigned group = block_idx;
    if (group >= groups) {
        return;
    }
    const unsigned offset = FLT_ROUNDS == 1 ? 0 : 8;
    __ubuf__ int selected[8];
    asc_copy_gm2ub(selected, tables + 16 * static_cast<unsigned long long>(group) + offset, sizeof(selected));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * static_cast<unsigned long long>(group), selected, sizeof(selected));
    asc_sync();
}
```

### SIMT programming: Check each channel’s requested rounding direction

Before quantization, each thread checks one channel. It writes 1 when the current rounding direction is known and matches the request, and 0 otherwise. On the tested configuration, input `[-1, 0, 1, 2]` produces `[0, 0, 1, 0]`.

```cpp
#include <asc/std/cfloat>

__global__ void validate_rounding_modes(const int* requested, int* matches, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        const int rounding = FLT_ROUNDS;
        matches[i] = rounding >= 0 && requested[i] == rounding;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cfloat.md)
