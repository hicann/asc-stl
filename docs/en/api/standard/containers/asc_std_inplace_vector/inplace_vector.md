# asc::std::inplace_vector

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

Header: `<asc/std/inplace_vector>`.

`asc::std::inplace_vector` stores elements in fixed-capacity storage inside the object.

The fixed-capacity container is available on Host and Device from C++17. Checked members require a host-only translation unit with exceptions enabled.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Declaration

```cpp
namespace asc::std {
template<class T, asc::std::size_t Capacity> class inplace_vector;
} // namespace asc::std
```

## Constraints

- Element storage is inside the container object and is not dynamically allocated; Capacity is the compile-time fixed capacity.
- [`at`](inplace_vector_at.md), [`emplace_back`](inplace_vector_emplace_back.md), [`push_back`](inplace_vector_push_back.md), [`insert`](inplace_vector_insert.md), [`reserve`](inplace_vector_reserve.md) and [`resize`](inplace_vector_resize.md) require a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Disabling exceptions or defining `asc_stl_lib_disable_exceptions` hides these members. Freestanding builds and mixed BiSheng translation units also omit them.
- The container does not provide `try_append_range`.
- `try_push_back` and `try_emplace_back` return `optional<T&>`; they return an empty object when capacity is insufficient. `unchecked` insertion requires the caller to guarantee remaining capacity in advance.
- Element operations must not throw on Device. See each member for Host exception behavior. A `constexpr` declaration does not guarantee that the entire container can be evaluated at compile time in C++17 or C++20.

## Example

### SIMT

Each thread handles four routing scores in one row. Negative scores are invalid. Sum the valid scores to form the row’s normalization denominator. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [20, 0, 5].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_class(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    const Candidates& active = scores;
    int total = 0;
    for (auto it = active.begin(); it != active.end(); ++it) {
        total += *it;
    }
    output[row] = total;
}
```

### SIMD

Each core gathers nonnegative routing scores from four GM entries and broadcasts the active count to eight consumer shards for that row. Align output to 32 bytes. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce eight copies of 3, 0 and 3 respectively.

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_counts(__ubuf__ int* dst, int count)
{
    unsigned valid = 8;
    vector_bool mask = asc_update_mask_b32(valid);
    vector_int32_t value;
    asc_duplicate_scalar(value, count, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_route_count(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    __ubuf__ int counts[8];
    fill_counts(counts, static_cast<int>(scores.size()));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, counts, sizeof(counts));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_inplace_vector.md)
