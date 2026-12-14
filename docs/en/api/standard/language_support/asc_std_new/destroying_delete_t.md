# asc::std::destroying_delete_t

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

`asc::std::destroying_delete_t` provides an empty tag type that can be used for ordinary overload selection. Starting from C++17, both the tag type and the corresponding object `asc::std::destroying_delete` are available.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

```cpp
namespace asc::std {
struct destroying_delete_t {
    explicit destroying_delete_t() = default;
};
} // namespace asc::std
```

## Constraints

- The declaration of the tag performs no object destruction or memory release.
- The compiler's destroying delete mechanism is governed by language and Host standard type rules; this library's tag does not add that language mechanism to C++17 and does not promise to replace the Host standard types required by the compiler.

## Example

### SIMD programming: Commit a row peak using a tag

An explicitly constructed tag selects the finish operation. After merging two peaks, the supplied helper destroys the record and publishes the row peak. Input [2,8,9,4] gives [8,9].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace destroying_delete_t_tiles_simd_detail {
struct Peak {
    int value;
    int* result;
    __aicore__ ~Peak() { *result = value; }
};
__aicore__ void finish(Peak* peak, asc::std::destroying_delete_t)
{
    peak->~Peak();
}

__aicore__ int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::destroying_delete_t, int>);
    int committed = 0;
    alignas(Peak) unsigned char bytes[sizeof(Peak)];
    auto* peak = ::new (static_cast<void*>(bytes)) Peak{a > b ? a : b, &committed};
    const asc::std::destroying_delete_t tag{};
    finish(peak, tag);
    return committed;
}
}

__global__ __vector__ void destroying_delete_t_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
        results[i] = destroying_delete_t_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Commit a row peak using a tag

An explicitly constructed tag selects the finish operation. After merging two peaks, the supplied helper destroys the record and publishes the row peak. Input [2,8,9,4] gives [8,9].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace destroying_delete_t_tiles_simt_detail {
struct Peak {
    int value;
    int* result;
    CANN_ASC_STL_SIMT_API ~Peak() { *result = value; }
};
CANN_ASC_STL_SIMT_API void finish(Peak* peak, asc::std::destroying_delete_t)
{
    peak->~Peak();
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::destroying_delete_t, int>);
    int committed = 0;
    alignas(Peak) unsigned char bytes[sizeof(Peak)];
    auto* peak = ::new (static_cast<void*>(bytes)) Peak{a > b ? a : b, &committed};
    const asc::std::destroying_delete_t tag{};
    finish(peak, tag);
    return committed;
}
}

__global__ void destroying_delete_t_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = destroying_delete_t_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
