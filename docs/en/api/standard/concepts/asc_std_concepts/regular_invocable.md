# asc::std::regular_invocable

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

Tests the call for the supplied argument types. Equal inputs must yield equivalent results and the call must leave the callable and its arguments unchanged.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool regular_invocable = invocable<Fn, Args...>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept regular_invocable = invocable<Fn, Args...>;
}
```

Fn is the callable type and Args... gives the argument types in order. Equal inputs must give equal results, and the call must preserve the callable and its arguments.

## Constraints

- The syntactic determination is the same as invocable; it additionally requires that invocations preserve equality and do not modify the function object or the arguments. These semantic requirements are not automatically verified by the concept value alone.

## Example

### SIMT programming: Apply a deterministic positive feature gate

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_regular_invocable {
struct Positive {
    CANN_ASC_STL_API bool operator()(int value) const noexcept { return value > 0; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::regular_invocable<Positive, T>);
    return Positive{}(x) ? x : T(0);
}
}

__global__ void apply_regular_invocable(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_regular_invocable::select(left[i], right[i]);
    }
}
```

### SIMD programming: Derive a shared vector gain from channel metadata

Control code selects a gain from two metadata fields per channel. Scale eight contiguous float features with the selected value. The helper enforces the type requirement on the metadata operation.

```cpp
#include <asc/std/concepts>

namespace concept_regular_invocable {
struct Positive {
    CANN_ASC_STL_API bool operator()(int value) const noexcept { return value > 0; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::regular_invocable<Positive, T>);
    return Positive{}(x) ? x : T(0);
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_regular_invocable_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void gate_regular_invocable_tile(__gm__ float* input, __gm__ int* metadata,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int first = metadata[2 * tile];
    const int second = metadata[2 * tile + 1];
    const float gain = static_cast<float>(concept_regular_invocable::select(first, second));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_regular_invocable_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
