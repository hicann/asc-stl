# asc::std::nothrow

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

This constant can be passed as a function argument to select a failure-handling convention. The receiving function implements that behavior.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

```cpp
namespace asc::std {
inline constexpr nothrow_t nothrow{};
} // namespace asc::std
```

## Constraints

- This ASC-STL tag is distinct from the native standard library type. This header provides no dynamic allocation overload taking this tag.

## Example

### SIMD programming: Read an optional channel bias

The nothrow tag selects a pointer-returning lookup. A missing channel yields a null pointer and preserves the sample. The helper only consults an existing local bias table. Input [8,1,5,-1] gives [6,5].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace nothrow_tiles_simd_detail {
__aicore__ const int* lookup(const int* values, int channel, asc::std::nothrow_t)
{
    return channel >= 0 && channel < 2 ? values + channel : nullptr;
}

__aicore__ int process(int a, int b)
{
    const int bias[] = {3, -2};
    const int* selected = lookup(bias, b, asc::std::nothrow);
    return selected ? a + *selected : a;
}
}

__global__ __vector__ void nothrow_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
        results[i] = nothrow_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Read an optional channel bias

The nothrow tag selects a pointer-returning lookup. A missing channel yields a null pointer and preserves the sample. The helper only consults an existing local bias table. Input [8,1,5,-1] gives [6,5].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace nothrow_tiles_simt_detail {
CANN_ASC_STL_SIMT_API const int* lookup(const int* values, int channel, asc::std::nothrow_t)
{
    return channel >= 0 && channel < 2 ? values + channel : nullptr;
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    const int bias[] = {3, -2};
    const int* selected = lookup(bias, b, asc::std::nothrow);
    return selected ? a + *selected : a;
}
}

__global__ void nothrow_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = nothrow_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
