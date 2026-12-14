# asc::std::linear_congruential_engine::seed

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

`asc::std::linear_congruential_engine::seed` resets the state of the random number engine with the specified seed.

Standard semantics reference: [cppreference `random`](https://en.cppreference.com/w/cpp/header/random).

## Function Prototype

Member of: [`asc::std::linear_congruential_engine`](linear_congruential_engine.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside the asc::std::linear_congruential_engine class; template parameters and other members are provided by the enclosing class.
constexpr void seed(result_type seed) noexcept;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside the asc::std::linear_congruential_engine class; template parameters and other members are provided by the enclosing class.
template<class Sseq, enable_if_t<detail::__is_seed_sequence<Sseq, linear_congruential_engine>::value, int> = 0>
constexpr void seed(Sseq& sequence) noexcept;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `seed` | Input | Seed value used to initialize or reset the state of the pseudorandom number engine. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Sseq` | Seed sequence type; must be no-argument callable as sequence() to produce unsigned integers, and does not follow the generate(first, last) protocol of the standard seed_seq. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `sequence` | Input/Output | Seed value used to initialize or reset the state of the pseudorandom number engine. |

## Return Value

No return value.

## Constraints

- Both overloads reduce the seed integer modulo the effective modulus. When `M` is zero, this keeps the low bits representable in `result_type`. If `C` and the remainder are both zero, the initial state is 1. Otherwise the remainder is the initial state.
- A seed object supplies one integer through the call `sequence()`.

- Provides the standard seed, discard, generation, and equality comparison members that do not accept a seed_seq.

## Example

### SIMT programming: Generate reproducible sample masks

The token supplies a record seed. Use the low bit of a generated word as a zero-or-one mask. Each thread reads one token and value and writes to the matching output position.

```cpp
#include <asc/std/random>

__global__ void process_linear_congruential_engine_seed(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    Engine engine;
    engine.seed(token);
    const float gain = static_cast<float>(engine() & 1u);
    output[i] = value * gain;
}
```

### SIMD programming: Generate reproducible sample masks for a complete tile

The token supplies a record seed. Use the low bit of a generated word as a zero-or-one mask. Each vector core derives a shared gain from one channel token and applies it to eight contiguous floats.

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_linear_congruential_engine_seed_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_linear_congruential_engine_seed_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    Engine engine;
    engine.seed(token);
    const float gain = static_cast<float>(engine() & 1u);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_linear_congruential_engine_seed_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [`asc::std::linear_congruential_engine`](linear_congruential_engine.md)
- [API list for this header](asc_std_random.md)
