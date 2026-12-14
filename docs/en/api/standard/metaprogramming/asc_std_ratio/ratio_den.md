# asc::std::ratio::den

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

Header: `<asc/std/ratio>`.

`asc::std::ratio::den` stores the positive denominator of the reduced fraction.

Standard semantics reference: [cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio).

## Declaration

`asc::std::ratio<Numerator, Denominator>::den` is a static `constexpr` member of type `const intmax_t`. Its value is the absolute value of the denominator divided by the greatest common divisor, and the result is positive.

```cpp
using R = asc::std::ratio<6, -8>;
static_assert(R::num == -3);
static_assert(R::den == 4);
```

## Constraints

The denominator must be nonzero. This implementation takes the absolute value of each argument before reducing the fraction, so neither argument can be `INTMAX_MIN`. The resulting denominator is always positive.

## Example

### SIMT programming: Convert clock ticks using a reduced denominator

The input contains sampling ticks with four steps per period. Resolve the ratio at compile time, then scale the data by 1/4. Launch a one-dimensional grid over the actual element count. Extra threads return before accessing either buffer.

```cpp
#include <asc/std/ratio>

__global__ void apply_ratio_den(const float* input, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using scale = asc::std::ratio<6, 8>;
    constexpr float factor = 1.0f / static_cast<float>(scale::den);
    output[i] = input[i] * factor;
}
```

### SIMD programming: Convert clock ticks using a reduced denominator for tiled input

The input contains sampling ticks with four steps per period. Resolve the ratio at compile time, then scale the data by 1/4. Each core loads eight floats into local memory and multiplies the vector by one shared factor.

```cpp
#include <asc/std/ratio>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_ratio_den_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_ratio_den_tile(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using scale = asc::std::ratio<6, 8>;
    constexpr float gain = 1.0f / static_cast<float>(scale::den);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_ratio_den_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_ratio.md)
