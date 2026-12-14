# `asc::std::operator!=` (uniform_real_distribution)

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

Compares the distribution parameters; equivalent to comparing the lower and upper bounds.

## Function Prototype

The following is a friend function declaration in the `asc::std` namespace; execution-space macros are omitted.

```cpp
// Inside the body of the uniform_real_distribution class template; the class name of the current instantiation is the injected-class-name.
friend constexpr bool operator!=(const uniform_real_distribution& left, const uniform_real_distribution& right) noexcept;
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

### SIMT programming: Sample channel gains

Use the record seed to sample a continuous gain in [0.5,1.5). Preserve the original amplitude when the channel requests a different interval from the baseline. Each thread reads one token and value and writes to the matching output position.

```cpp
#include <asc/std/random>

__global__ void process_uniform_real_distribution_operator_not_equal(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_real_distribution<float>;
    Engine engine(token);
    Distribution distribution(0.5f, 1.5f);
    const auto baseline = distribution;
    Distribution requested(0.5f, token % 2 ? 1.5f : 2.0f);
    const bool changed = baseline != requested;
    const float gain = !changed ? static_cast<float>(distribution(engine)) : 1.0f;
    output[i] = value * gain;
}
```

### SIMD programming: Sample channel gains for a complete tile

Use the record seed to sample a continuous gain in [0.5,1.5). Preserve the original amplitude when the channel requests a different interval from the baseline. Each vector core derives a shared gain from one channel token and applies it to eight contiguous floats.

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_uniform_real_distribution_operator_not_equal_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_uniform_real_distribution_operator_not_equal_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_real_distribution<float>;
    Engine engine(token);
    Distribution distribution(0.5f, 1.5f);
    const auto baseline = distribution;
    Distribution requested(0.5f, token % 2 ? 1.5f : 2.0f);
    const bool changed = baseline != requested;
    const float gain = !changed ? static_cast<float>(distribution(engine)) : 1.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_uniform_real_distribution_operator_not_equal_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_random.md)
