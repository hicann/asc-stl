# asc::std::philox_engine::round_consts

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

`asc::std::philox_engine::round_consts` gives the default seed, recurrence parameters, or round count of the current random number engine.

Standard semantics reference: [cppreference `random`](https://en.cppreference.com/w/cpp/header/random).

## Declaration

The following is a member declaration inside the `philox_engine` class. The initialization function generates an array of length WordCount / 2 whose elements are taken from the odd positions of the Constants parameter pack.

```cpp
static constexpr auto round_consts = make_round_consts();
```

## Constraints

- The random number engine supports only the unsigned integer state, seed, and counter forms declared on this page.
- No SeedSequence, streaming input/output, or shared global state is provided.

## Example

### SIMT programming: Replay masks for matching engine configurations

Compare the replay descriptor token with the engine’s round_consts field. Apply a fixed-seed mask to compatible records and preserve unmatched input for handling by the caller. Each thread reads one token and value and writes to the matching output position.

```cpp
#include <asc/std/random>

__global__ void process_philox_engine_round_consts(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::philox4x32;
    Engine engine(7);
    const bool compatible = token == Engine::round_consts[0];
    const float gain = compatible ? static_cast<float>(engine() & 1u) : 1.0f;
    output[i] = value * gain;
}
```

### SIMD programming: Replay masks for matching engine configurations for a complete tile

Compare the replay descriptor token with the engine’s round_consts field. Apply a fixed-seed mask to compatible records and preserve unmatched input for handling by the caller. Each vector core derives a shared gain from one channel token and applies it to eight contiguous floats.

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_philox_engine_round_consts_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_philox_engine_round_consts_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::philox4x32;
    Engine engine(7);
    const bool compatible = token == Engine::round_consts[0];
    const float gain = compatible ? static_cast<float>(engine() & 1u) : 1.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_philox_engine_round_consts_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [`asc::std::philox_engine`](philox_engine.md)
- [API list for this header](asc_std_random.md)
