# asc::std::allocator_traits::allocate_at_least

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

This page keeps the original entry for compatibility notes. `allocator_traits` has no `allocate_at_least` static member; this page does not promise the availability of the standard library member of the same name.

The provided free function is [`asc::std::allocate_at_least`](allocate_at_least.md), called in the form `asc::std::allocate_at_least(allocator, count)`.

## Function Prototype

The current product does not declare the interface named in this page's title. Use the provided interface described below.

## Parameters

This page declares no callable interface parameters.

## Return Value

This page declares no interface return value; see the Example section for the result of the alternative call.

## Constraints

- `allocator_traits` has no `allocate_at_least` static member; this page does not promise the availability of the standard library member of the same name.
- The provided free function is [`asc::std::allocate_at_least`](allocate_at_least.md), called in the form `asc::std::allocate_at_least(allocator, count)`.

## Example

### SIMD programming: Use the returned allocation capacity

This compatibility entry uses the public free function asc::std::allocate_at_least. The plain allocator requests one element and the fallback reports one. The allocator with a custom allocate_at_least rounds the request up to two elements. Use the returned pointer and count to construct both values and return the actual capacity. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace allocator_traits_allocate_at_least_record_simd_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    __aicore__ T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    __aicore__ void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    __aicore__ asc::std::size_t max_size() const noexcept { return 2; }
};

struct Rounded : Pool<int> {
    __aicore__ asc::std::allocation_result<int*> allocate_at_least(asc::std::size_t n)
    {
        if (n > 2) { return {nullptr, 0}; }
        return {allocate(2), 2};
    }
};

__aicore__ int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> exact{words, &reserved};
    auto one = asc::std::allocate_at_least(exact, 1);
    if (one.ptr != words || one.count != 1) { return -1; }
    exact.deallocate(one.ptr, one.count);
    Rounded rounded{{words, &reserved}};
    auto batch = asc::std::allocate_at_least(rounded, 1);
    if (!batch.ptr || batch.count < 2) { return -1; }
    asc::std::construct_at(batch.ptr, a);
    asc::std::construct_at(batch.ptr + 1, b);
    const int result = batch.ptr[0] + batch.ptr[1];
    asc::std::destroy_n(batch.ptr, 2);
    rounded.deallocate(batch.ptr, batch.count);
    return reserved == 0 ? result : -1;
}
}

__global__ __vector__ void allocator_traits_allocate_at_least_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = allocator_traits_allocate_at_least_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Use the returned allocation capacity

This compatibility entry uses the public free function asc::std::allocate_at_least. The plain allocator requests one element and the fallback reports one. The allocator with a custom allocate_at_least rounds the request up to two elements. Use the returned pointer and count to construct both values and return the actual capacity. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace allocator_traits_allocate_at_least_record_simt_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    CANN_ASC_STL_SIMT_API T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    CANN_ASC_STL_SIMT_API void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    CANN_ASC_STL_SIMT_API asc::std::size_t max_size() const noexcept { return 2; }
};

struct Rounded : Pool<int> {
    CANN_ASC_STL_SIMT_API asc::std::allocation_result<int*> allocate_at_least(asc::std::size_t n)
    {
        if (n > 2) { return {nullptr, 0}; }
        return {allocate(2), 2};
    }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> exact{words, &reserved};
    auto one = asc::std::allocate_at_least(exact, 1);
    if (one.ptr != words || one.count != 1) { return -1; }
    exact.deallocate(one.ptr, one.count);
    Rounded rounded{{words, &reserved}};
    auto batch = asc::std::allocate_at_least(rounded, 1);
    if (!batch.ptr || batch.count < 2) { return -1; }
    asc::std::construct_at(batch.ptr, a);
    asc::std::construct_at(batch.ptr + 1, b);
    const int result = batch.ptr[0] + batch.ptr[1];
    asc::std::destroy_n(batch.ptr, 2);
    rounded.deallocate(batch.ptr, batch.count);
    return reserved == 0 ? result : -1;
}
}

__global__ void allocator_traits_allocate_at_least_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = allocator_traits_allocate_at_least_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [`asc::std::allocator_traits`](allocator_traits.md)
- [API list for this header](asc_std_memory.md)
