# asc::std::nothrow_t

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

Header: `<asc/std/new>`.

This tag type can be passed as a function argument to select a failure-handling convention. The receiving function implements that behavior.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

```cpp
namespace asc::std {
struct nothrow_t {
    explicit nothrow_t() = default;
};
} // namespace asc::std
```

## Constraints

- This ASC-STL tag is distinct from the native standard library type. This header provides no dynamic allocation overload taking this tag.

## Example

### SIMD programming: Select a fallible channel lookup

Both a named nothrow_t and a temporary select the lookup overload. An index outside the table returns a null pointer. Input [3,1,5,2] gives [12,10].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace nothrow_t_tiles_simd_detail {
__aicore__ const int* find_scale(const int* scales, int index, asc::std::nothrow_t)
{
    return index >= 0 && index < 2 ? scales + index : nullptr;
}

__aicore__ int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::nothrow_t, int>);
    const int scales[] = {2, 4};
    const asc::std::nothrow_t checked{};
    const int* scale = find_scale(scales, b, checked);
    const int* fallback = find_scale(scales, 0, asc::std::nothrow_t{});
    return a * (scale ? *scale : *fallback);
}
}

__global__ __vector__ void nothrow_t_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = nothrow_t_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Select a fallible channel lookup

Both a named nothrow_t and a temporary select the lookup overload. An index outside the table returns a null pointer. Input [3,1,5,2] gives [12,10].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace nothrow_t_tiles_simt_detail {
CANN_ASC_STL_SIMT_API const int* find_scale(const int* scales, int index, asc::std::nothrow_t)
{
    return index >= 0 && index < 2 ? scales + index : nullptr;
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::nothrow_t, int>);
    const int scales[] = {2, 4};
    const asc::std::nothrow_t checked{};
    const int* scale = find_scale(scales, b, checked);
    const int* fallback = find_scale(scales, 0, asc::std::nothrow_t{});
    return a * (scale ? *scale : *fallback);
}
}

__global__ void nothrow_t_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = nothrow_t_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

This example is expected to fail compilation.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

extern "C" __global__ __vector__ void rejected_example_new_nothrow_t(__gm__ int* out)
{
    void* ptr = ::operator new(sizeof(int), asc::std::nothrow);
    out[0] = ptr != nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
