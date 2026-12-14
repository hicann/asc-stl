# `asc::std::operator!=` (philox_engine)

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

Header: `<asc/std/random>`.

Compares the engine states; when the states are equal, the sequences produced afterwards are identical.

## Function Prototype

The following is a friend function declaration in the `asc::std` namespace; execution-space macros are omitted.

```cpp
// Inside the body of the philox_engine class template; the class name of the current instantiation is the injected-class-name.
friend constexpr bool operator!=(const philox_engine& left, const philox_engine& right) noexcept;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left operand of the comparison; the comparison does not modify it. |
| `right` | Input | The right operand of the comparison; the comparison does not modify it. |

## Return Value

Returns `bool`: `true` when the comparison relation holds, otherwise `false`.

## Constraints

- This is a non-template friend defined inside the class; it participates in comparison through argument-dependent lookup (ADL).
- The comparison does not advance the engine and does not generate random numbers.

## Example

### SIMT programming: Check random replay checkpoints

Compare the complete engine state after skipping token words with a saved starting state. Keep records that can replay from that checkpoint. Each thread reads one token and value and writes to the matching output position.

```cpp
#include <asc/std/random>

__global__ void process_philox_engine_operator_not_equal(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::philox4x32;
    Engine engine(7), saved(7);
    engine.discard(token);
    const bool changed = engine != saved;
    const float gain = changed ? 0.0f : 1.0f;
    output[i] = value * gain;
}
```

### SIMD programming: Check random replay checkpoints for a complete tile

Compare the complete engine state after skipping token words with a saved starting state. Keep records that can replay from that checkpoint. Each vector core derives a shared gain from one channel token and applies it to eight contiguous floats.

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_philox_engine_operator_not_equal_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_philox_engine_operator_not_equal_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::philox4x32;
    Engine engine(7), saved(7);
    engine.discard(token);
    const bool changed = engine != saved;
    const float gain = changed ? 0.0f : 1.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_philox_engine_operator_not_equal_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_random.md)
