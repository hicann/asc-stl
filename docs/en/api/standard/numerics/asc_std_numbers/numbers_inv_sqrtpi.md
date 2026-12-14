# asc::std::numbers::inv_sqrtpi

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

Header: `<asc/std/numbers>`.

`asc::std::numbers::inv_sqrtpi` represents the reciprocal square root of pi, 1/√π. This named object is declared `inline constexpr double`. Its binary64 value is approximately 0.56418958354775628.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
inline constexpr double inv_sqrtpi = 0x1.20dd750429b6d11ae3a914fed7fep-1;
}
```

## Constraints

- The object is available in C++17 and C++20. It takes no template or function arguments. The binary64 value is rounded independently. Widening `inv_sqrtpi_v<float>` to double preserves only its binary32 approximation.
- A kernel may read the constant at compile time and write an integer result. On the 950 target, BiSheng rejects multiplication of a runtime double loaded from GM in an AI Core function, including a SIMT build.

## Example

### SIMT programming: Normalize a Gaussian kernel for indexed samples

The input holds samples of exp(−x²). One thread gathers one valid index and converts the value into unit-integral Gaussian density samples. The output follows the index order. For example, 0.5 produces approximately 0.282095.

```cpp
#include <asc/std/numbers>

__global__ void normalize_gaussian_named_fp64(const float* input, const unsigned* indices,
                    float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float factor = static_cast<float>(asc::std::numbers::inv_sqrtpi);
    output[i] = input[indices[i]] * factor;
}
```

### SIMD programming: Normalize a Gaussian kernel for contiguous tiles

Each vector core processes eight contiguous floats containing samples of exp(−x²) and produces unit-integral Gaussian density samples. Pass one conversion factor to the vector-by-scalar multiply and store 32 bytes. For example, 0.5 yields approximately 0.282095.

```cpp
#include <asc/std/numbers>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_numbers_inv_sqrtpi_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void normalize_density_named_fp64(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    constexpr float gain = static_cast<float>(asc::std::numbers::inv_sqrtpi);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_numbers_inv_sqrtpi_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
