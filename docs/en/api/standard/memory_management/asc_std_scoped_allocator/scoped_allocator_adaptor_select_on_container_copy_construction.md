# asc::std::scoped_allocator_adaptor::select_on_container_copy_construction

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: This page is a compatibility note; the described interface is not provided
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

This page keeps the original entry for compatibility notes. The adaptor itself has no `select_on_container_copy_construction()` member; nor does it recursively select inner allocators. An outer member of the same name may be visible through inheritance, but it must not be treated on that basis as a member returning a complete adaptor.

An ordinary copy can directly copy the adaptor object; if the outer allocator's copy selection is needed, use `allocator_traits` explicitly on the outer type and handle the inner allocators yourself.

## Function Prototype

The current product does not declare the interface named in this page's title. Use the provided interface described below.

## Parameters

This page declares no callable interface parameters.

## Return Value

This page declares no interface return value; see the Example section for the result of the alternative call.

## Constraints

- The adaptor itself has no `select_on_container_copy_construction()` member; nor does it recursively select inner allocators. An outer member of the same name may be visible through inheritance, but it must not be treated on that basis as a member returning a complete adaptor.
- An ordinary copy can directly copy the adaptor object; if the outer allocator's copy selection is needed, use `allocator_traits` explicitly on the outer type and handle the inner allocators yourself.

## Example

### SIMD programming: Select resources for a tile copy

Select a copy of the outer resource through its traits and provide the inner resource explicitly. The adaptor has no recursive copy-selection member. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/scoped_allocator>
#include "c_api/asc_simd.h"
#include <asc/std/cstddef>
#include <asc/std/memory>

namespace scoped_allocator_adaptor_select_on_container_copy_construction_tile_simd_detail {
template<class T>
struct Pool {
    using value_type = T;
    using pointer = T*;
    using size_type = unsigned;
    using difference_type = asc::std::ptrdiff_t;
    template<class U> struct rebind { using other = Pool<U>; };

    T* slots = nullptr;
    unsigned* reserved = nullptr;
    __aicore__ unsigned max_size() const noexcept { return slots ? 2 : 0; }
    __aicore__ T* allocate(unsigned n)
    {
        if (!reserved || *reserved || n == 0 || n > max_size()) { return nullptr; }
        *reserved = n;
        return slots;
    }
    __aicore__ void deallocate(T* p, unsigned n)
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    __aicore__ bool operator==(const Pool& other) const { return slots == other.slots; }
};

__aicore__ int tile_count(int a, int b)
{
    int first[2]{}, second[2]{};
    unsigned first_busy = 0, second_busy = 0;
    Pool<int> outer{first, &first_busy}, inner{second, &second_busy};
    using Scope = asc::std::scoped_allocator_adaptor<Pool<int>, Pool<int>>;
    Scope scope(outer, inner);
    using Traits = asc::std::allocator_traits<Scope::outer_allocator_type>;
    auto selected = Traits::select_on_container_copy_construction(scope.outer_allocator());
    Scope copy(selected, inner);
    return copy == scope ? a + b : -1;
}
}

__global__ __vector__ void scoped_allocator_adaptor_select_on_container_copy_construction_tile_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = scoped_allocator_adaptor_select_on_container_copy_construction_tile_simd_detail::tile_count(lengths[2 * row], lengths[2 * row + 1]);
    if (count <= 0 || count > 8) { return; }

    __ubuf__ int values[8];
    const unsigned bytes = static_cast<unsigned>(count) * sizeof(int);
    asc_copy_gm2ub_align(values, input + 8 * row, bytes);
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + 8 * row, values, bytes);
    asc_sync();
}
```

### SIMT programming: Select resources for a tile copy

Select a copy of the outer resource through its traits and provide the inner resource explicitly. The adaptor has no recursive copy-selection member. Threads compute independent element counts for two tiles. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each has its own scratch area. Input contains two nonnegative lengths per tile. Pool wraps two caller-provided elements and admits one outstanding reservation at a time.

```cpp
#include <asc/std/scoped_allocator>
#include <asc/std/cstddef>
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace scoped_allocator_adaptor_select_on_container_copy_construction_tile_simt_detail {
template<class T>
struct Pool {
    using value_type = T;
    using pointer = T*;
    using size_type = unsigned;
    using difference_type = asc::std::ptrdiff_t;
    template<class U> struct rebind { using other = Pool<U>; };

    T* slots = nullptr;
    unsigned* reserved = nullptr;
    CANN_ASC_STL_SIMT_API unsigned max_size() const noexcept { return slots ? 2 : 0; }
    CANN_ASC_STL_SIMT_API T* allocate(unsigned n)
    {
        if (!reserved || *reserved || n == 0 || n > max_size()) { return nullptr; }
        *reserved = n;
        return slots;
    }
    CANN_ASC_STL_SIMT_API void deallocate(T* p, unsigned n)
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    CANN_ASC_STL_SIMT_API bool operator==(const Pool& other) const { return slots == other.slots; }
};

CANN_ASC_STL_SIMT_API int tile_count(int a, int b)
{
    int first[2]{}, second[2]{};
    unsigned first_busy = 0, second_busy = 0;
    Pool<int> outer{first, &first_busy}, inner{second, &second_busy};
    using Scope = asc::std::scoped_allocator_adaptor<Pool<int>, Pool<int>>;
    Scope scope(outer, inner);
    using Traits = asc::std::allocator_traits<Scope::outer_allocator_type>;
    auto selected = Traits::select_on_container_copy_construction(scope.outer_allocator());
    Scope copy(selected, inner);
    return copy == scope ? a + b : -1;
}
}

__global__ void scoped_allocator_adaptor_select_on_container_copy_construction_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = scoped_allocator_adaptor_select_on_container_copy_construction_tile_simt_detail::tile_count(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [`asc::std::scoped_allocator_adaptor`](scoped_allocator_adaptor.md)
- [API list for this header](asc_std_scoped_allocator.md)
