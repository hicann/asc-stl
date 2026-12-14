# asc::std::numbers::phi_v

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

`asc::std::numbers::phi_v` represents the golden ratio (1 + √5)/2. Its float instantiation is approximately 1.61803401.

Standard semantics reference: [cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers).

## Declaration

```cpp
namespace asc::std::numbers {
template<class Tp> inline constexpr Tp phi_v = __numbers<Tp>::__phi();
}
```

## Constraints

- Both C++17 and C++20 are supported. The type template parameter `Tp` has only a float implementation. Instantiating int, double or long double triggers a compile-time assertion.
- The two qualified forms, `asc::std::phi_v<float>` and `asc::std::numbers::phi_v<float>`, yield the same binary32 value. The separate named double object is `asc::std::numbers::phi`.

## Example

### SIMT programming: Generate golden-ratio bounding boxes for indexed samples

The input holds short sides of anchor boxes. One thread gathers one valid index and converts the value into corresponding long sides. The output follows the index order. For example, 1 produces approximately 1.618034.

```cpp
#include <asc/std/numbers>

__global__ void long_anchor_sides_named_fp32(const float* input, const unsigned* indices,
                    float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float factor = asc::std::numbers::phi_v<float>;
    output[i] = input[indices[i]] * factor;
}
```

### SIMD programming: Generate golden-ratio bounding boxes for contiguous tiles

Each vector core processes eight contiguous floats containing short sides of anchor boxes and produces corresponding long sides. Pass one conversion factor to the vector-by-scalar multiply and store 32 bytes. For example, 1 yields approximately 1.618034.

```cpp
#include <asc/std/numbers>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_numbers_phi_v_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void make_anchor_widths_named_fp32(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    constexpr float gain = asc::std::numbers::phi_v<float>;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_numbers_phi_v_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_numbers.md)
