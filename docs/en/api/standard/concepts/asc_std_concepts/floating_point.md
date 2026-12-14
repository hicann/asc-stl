# asc::std::floating_point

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

Header: `<asc/std/concepts>`.

Tests whether a type is a floating-point type, including its const and volatile forms.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class T>
inline constexpr bool floating_point = is_floating_point_v<T>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class T>
concept floating_point = is_floating_point_v<T>;
}
```

T is the type to inspect. An object type, a reference type or a type with const or volatile qualifiers can be supplied.

## Constraints

- `is_floating_point_v<T>` is true, determined by the floating-point type traits supported by the product.

## Example

### SIMT programming: Average two features

A one-dimensional grid processes paired single-precision features. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_floating_point {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::floating_point<T>);
    return (x + y) * T(0.5);
}
}

__global__ void apply_floating_point(const float* left, const float* right,
                          float* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_floating_point::select(left[i], right[i]);
    }
}
```

### SIMD programming: Derive a shared vector gain from channel metadata

Control code selects a gain from two metadata fields per channel. Scale eight contiguous float features with the selected value. The helper enforces the type requirement on the metadata operation.

```cpp
#include <asc/std/concepts>

namespace concept_floating_point {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::floating_point<T>);
    return (x + y) * T(0.5);
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_floating_point_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void gate_floating_point_tile(__gm__ float* input, __gm__ float* metadata,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float first = metadata[2 * tile];
    const float second = metadata[2 * tile + 1];
    const float gain = static_cast<float>(concept_floating_point::select(first, second));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_floating_point_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
