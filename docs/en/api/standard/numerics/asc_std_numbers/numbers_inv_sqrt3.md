# asc::std::numbers::inv_sqrt3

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

`asc::std::numbers::inv_sqrt3` represents the reciprocal of the positive square root of 3, 1/√3. This named object is declared `inline constexpr double`. Its binary64 value is approximately 0.57735026918962573.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
inline constexpr double inv_sqrt3 = 0x1.279a74590331c4d218f81e4afb25p-1;
}
```

## Constraints

- The object is available in C++17 and C++20. It takes no template or function arguments. The binary64 value is rounded independently. Widening `inv_sqrt3_v<float>` to double preserves only its binary32 approximation.
- A kernel may read the constant at compile time and write an integer result. On the 950 target, BiSheng rejects multiplication of a runtime double loaded from GM in an AI Core function, including a SIMT build.

## Example

### SIMT programming: Compute uniform-noise standard deviations for indexed samples

The input holds half-widths of symmetric uniform distributions. One thread gathers one valid index and converts the value into noise standard deviations. The output follows the index order. For example, 1 produces approximately 0.57735.

```cpp
#include <asc/std/numbers>

__global__ void uniform_stddev_named_fp64(const float* input, const unsigned* indices,
                    float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float factor = static_cast<float>(asc::std::numbers::inv_sqrt3);
    output[i] = input[indices[i]] * factor;
}
```

### SIMD programming: Compute uniform-noise standard deviations for contiguous tiles

Each vector core processes eight contiguous floats containing half-widths of symmetric uniform distributions and produces noise standard deviations. Pass one conversion factor to the vector-by-scalar multiply and store 32 bytes. For example, 1 yields approximately 0.57735.

```cpp
#include <asc/std/numbers>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_numbers_inv_sqrt3_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void convert_half_ranges_named_fp64(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    constexpr float gain = static_cast<float>(asc::std::numbers::inv_sqrt3);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_numbers_inv_sqrt3_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
