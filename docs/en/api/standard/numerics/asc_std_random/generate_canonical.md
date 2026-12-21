# asc::std::generate_canonical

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

`asc::std::generate_canonical` generates floating-point random values of the specified precision using the caller-provided random number engine.

Standard semantics reference: [cppreference `random`](https://en.cppreference.com/w/cpp/header/random).

## Function Prototype

```cpp
namespace asc::std {
template<class RealType, size_t Bits, class URng> constexpr RealType generate_canonical(URng& generator) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `RealType` | Numeric type produced by the random number engine or distribution; must meet the integer/floating-point requirements of the current engine or distribution. |
| `Bits` | Requested number of bits of random precision; the actual precision does not exceed the significant digits of float, and multiple calls to generator may be needed. |
| `URng` | Uniform random bit generator type providing a no-argument call, min, and max. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `generator` | Input/Output | Generator providing the random numbers; its state may advance during the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `RealType` | Returns a normalized float value in the [0, 1) interval; may consume multiple engine outputs. |

## Constraints

- The random number engine is provided by the caller and must satisfy the URBG requirements.
- The result type is float.
The generator must satisfy `min() < max()`. This condition is checked at compile time.

## Example

### SIMT programming: Generate multiplicative jitter

Use the record seed to generate a single-precision weight in [0,1) and scale the input. Each thread reads one token and value and writes to the matching output position.

```cpp
#include <asc/std/random>

__global__ void process_generate_canonical(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    Engine engine(token);
    const float gain = asc::std::generate_canonical<float, 12>(engine);
    output[i] = value * gain;
}
```

### SIMD programming: Generate multiplicative jitter for a complete tile

Use the record seed to generate a single-precision weight in [0,1) and scale the input. Each vector core derives a shared gain from one channel token and applies it to eight contiguous floats.

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_generate_canonical_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_generate_canonical_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    Engine engine(token);
    const float gain = asc::std::generate_canonical<float, 12>(engine);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_generate_canonical_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_random.md)
