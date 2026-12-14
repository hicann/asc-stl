# asc::std::strict_weak_order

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

Tests whether the comparator can be called for the supplied types. A strict weak order must also obey ordering rules, including that no value precedes itself.

Standard semantics reference: [cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts).

## Declaration

C++17 variable template

```cpp
namespace asc::std {
template <class R, class T, class U>
inline constexpr bool strict_weak_order = relation<R, T, U>;
}
```

C++20 concept

```cpp
namespace asc::std {
template <class R, class T, class U>
concept strict_weak_order = relation<R, T, U>;
}
```

R is the binary predicate type. T and U are the element types. Calls with (T,T), (U,U), (T,U) and (U,T) must all yield Boolean-testable results.

## Constraints

- The syntactic condition is relation<R,T,U>; it additionally requires the strict relation to be irreflexive and transitive, and the equivalence relation defined by mutual non-less-than to be transitive. The compiler does not automatically prove these mathematical properties.

## Example

### SIMT programming: Select candidates using a strict weak order

A one-dimensional grid processes paired integer inputs. The generic helper checks its type requirements at compile time. The kernel writes the computed result for each record.

```cpp
#include <asc/std/concepts>

namespace concept_strict_weak_order {
struct Less {
    CANN_ASC_STL_API bool operator()(int a, int b) const noexcept { return a < b; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::strict_weak_order<Less, T, T>);
    return Less{}(x, y) ? x : y;
}
}

__global__ void apply_strict_weak_order(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_strict_weak_order::select(left[i], right[i]);
    }
}
```

### SIMD programming: Derive a shared vector gain from channel metadata

Control code selects a gain from two metadata fields per channel. Scale eight contiguous float features with the selected value. The helper enforces the type requirement on the metadata operation.

```cpp
#include <asc/std/concepts>

namespace concept_strict_weak_order {
struct Less {
    CANN_ASC_STL_API bool operator()(int a, int b) const noexcept { return a < b; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::strict_weak_order<Less, T, T>);
    return Less{}(x, y) ? x : y;
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_strict_weak_order_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void gate_strict_weak_order_tile(__gm__ float* input, __gm__ int* metadata,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int first = metadata[2 * tile];
    const int second = metadata[2 * tile + 1];
    const float gain = static_cast<float>(concept_strict_weak_order::select(first, second));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_strict_weak_order_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_concepts.md)
