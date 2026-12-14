# asc::std::align_val_t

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

This scoped enum expresses an alignment in bytes. Global placement new accepts a caller-provided address. The caller is responsible for aligning that address for the object.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

The underlying type is the size_t type provided by the compiler; this is a scoped enum of ASC-STL itself.

```cpp
namespace asc::std {
enum class align_val_t : __SIZE_TYPE__ {};
}
```

## Constraints

- The caller must provide storage with sufficient alignment and capacity for the target type. Constructing the enum supplies no storage.

## Example

### SIMD programming: Plan scratch offsets

Round the end of the nonnegative payload up to a 32-byte boundary, then check for room for a 16-byte tile descriptor. A rejected reservation returns -1. Input [7,64,33,64] gives [32,-1].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace align_val_t_tiles_simd_detail {
__aicore__ int process(int a, int b)
{
    const asc::std::align_val_t alignment{32};
    const int bytes = static_cast<int>(alignment);
    const int start = (a + bytes - 1) / bytes * bytes;
    return start <= b && b - start >= 16 ? start : -1;
}
}

__global__ __vector__ void align_val_t_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
        results[i] = align_val_t_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Plan scratch offsets

Round the end of the nonnegative payload up to a 32-byte boundary, then check for room for a 16-byte tile descriptor. A rejected reservation returns -1. Input [7,64,33,64] gives [32,-1].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace align_val_t_tiles_simt_detail {
CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    const asc::std::align_val_t alignment{32};
    const int bytes = static_cast<int>(alignment);
    const int start = (a + bytes - 1) / bytes * bytes;
    return start <= b && b - start >= 16 ? start : -1;
}
}

__global__ void align_val_t_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = align_val_t_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
