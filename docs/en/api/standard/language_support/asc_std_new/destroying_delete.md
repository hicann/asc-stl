# asc::std::destroying_delete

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

`asc::std::destroying_delete` is a constant object of type `destroying_delete_t` that, starting from C++17, can be used as a tag argument for ordinary overloads.

## Declaration

```cpp
namespace asc::std {
inline constexpr destroying_delete_t destroying_delete{};
} // namespace asc::std
```

## Constraints

- The object itself holds no resources and performs no destruction or release operations.
- This vocabulary type does not change the compiler's delete expressions or destroying delete rules.

## Example

### SIMD programming: Finish a tile counter explicitly

A finish helper accepts the destroying_delete tag and invokes the destructor of a counter in caller-owned storage. The destructor publishes its final valid-element count to a local slot. Input [4,3,2,1] gives [7,3].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace destroying_delete_tiles_simd_detail {
struct Counter {
    int valid;
    int* committed;
    __aicore__ ~Counter() { *committed = valid; }
};
__aicore__ void finish(Counter* record, asc::std::destroying_delete_t)
{
    record->~Counter();
}

__aicore__ int process(int a, int b)
{
    int committed = 0;
    alignas(Counter) unsigned char storage[sizeof(Counter)];
    auto* counter = ::new (static_cast<void*>(storage)) Counter{a, &committed};
    counter->valid += b;
    finish(counter, asc::std::destroying_delete);
    return committed;
}
}

__global__ __vector__ void destroying_delete_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
        results[i] = destroying_delete_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Finish a tile counter explicitly

A finish helper accepts the destroying_delete tag and invokes the destructor of a counter in caller-owned storage. The destructor publishes its final valid-element count to a local slot. Input [4,3,2,1] gives [7,3].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace destroying_delete_tiles_simt_detail {
struct Counter {
    int valid;
    int* committed;
    CANN_ASC_STL_SIMT_API ~Counter() { *committed = valid; }
};
CANN_ASC_STL_SIMT_API void finish(Counter* record, asc::std::destroying_delete_t)
{
    record->~Counter();
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    int committed = 0;
    alignas(Counter) unsigned char storage[sizeof(Counter)];
    auto* counter = ::new (static_cast<void*>(storage)) Counter{a, &committed};
    counter->valid += b;
    finish(counter, asc::std::destroying_delete);
    return committed;
}
}

__global__ void destroying_delete_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = destroying_delete_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [`asc::std::destroying_delete_t`](destroying_delete_t.md)
- [API list for this header](asc_std_new.md)
