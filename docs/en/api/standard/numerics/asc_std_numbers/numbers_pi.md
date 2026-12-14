# asc::std::numbers::pi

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

`asc::std::numbers::pi` represents the ratio of a circle’s circumference to its diameter. This named object is declared `inline constexpr double`. Its binary64 value is approximately 3.1415926535897931.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
inline constexpr double pi = 0x1.921fb54442d18469898cc51701b8p+1;
}
```

## Constraints

- The object is available in C++17 and C++20. It takes no template or function arguments. The binary64 value is rounded independently. Widening `pi_v<float>` to double preserves only its binary32 approximation.
- A kernel may read the constant at compile time and write an integer result. On the 950 target, BiSheng rejects multiplication of a runtime double loaded from GM in an AI Core function, including a SIMT build.

## Example

### SIMT programming: Convert rotations to radians for indexed samples

The input holds rotations in turns. One thread gathers one valid index and converts the value into angles in radians. The output follows the index order. For example, 1 produces approximately 6.283185.

```cpp
#include <asc/std/numbers>

__global__ void turns_to_radians_named_fp64(const float* input, const unsigned* indices,
                    float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float factor = 2.0f * static_cast<float>(asc::std::numbers::pi);
    output[i] = input[indices[i]] * factor;
}
```

### SIMD programming: Convert rotations to radians for contiguous tiles

Each vector core processes eight contiguous floats containing rotations in turns and produces angles in radians. Pass one conversion factor to the vector-by-scalar multiply and store 32 bytes. For example, 1 yields approximately 6.283185.

```cpp
#include <asc/std/numbers>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_numbers_pi_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void rotation_angles_named_fp64(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    constexpr float gain = 2.0f * static_cast<float>(asc::std::numbers::pi);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_numbers_pi_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
