# asc::std::uninitialized_construct_using_allocator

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

This page keeps the original entry for compatibility notes. `<asc/std/memory>` currently does not provide `asc::std::uninitialized_construct_using_allocator`.

Ordinary objects can be constructed with [`construct_at`](construct_at.md) and destroyed with [`destroy_at`](destroy_at.md); this does not automatically inject an allocator. Types requiring allocator construction must have the arguments their constructors require passed explicitly by the caller.

## Function Prototype

The current product does not declare the interface named in this page's title. Use the provided interface described below.

## Parameters

This page declares no callable interface parameters.

## Return Value

This page declares no interface return value; see the Example section for the result of the alternative call.

## Constraints

- `<asc/std/memory>` currently does not provide `asc::std::uninitialized_construct_using_allocator`.
- Ordinary objects can be constructed with [`construct_at`](construct_at.md) and destroyed with [`destroy_at`](destroy_at.md); this does not automatically inject an allocator. Types requiring allocator construction must have the arguments their constructors require passed explicitly by the caller.

## Example

### SIMD programming: Construct a tile position from its resource offset

This compatibility entry uses the available alternative. The caller explicitly supplies the tag, resource and local count when constructing the record. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uninitialized_construct_using_allocator_record_simd_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    __aicore__ Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

__aicore__ int valid_length(int a, int b)
{
    const Resource region{a};
    alignas(Count) unsigned char bytes[sizeof(Count)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Count*>(bytes), asc::std::allocator_arg, region, b);
    const int count = tile->value;
    asc::std::destroy_at(tile);
    return count;
}
}

__global__ __vector__ void uninitialized_construct_using_allocator_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uninitialized_construct_using_allocator_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Construct a tile position from its resource offset

This compatibility entry uses the available alternative. The caller explicitly supplies the tag, resource and local count when constructing the record. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uninitialized_construct_using_allocator_record_simt_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    CANN_ASC_STL_SIMT_API Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    const Resource region{a};
    alignas(Count) unsigned char bytes[sizeof(Count)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Count*>(bytes), asc::std::allocator_arg, region, b);
    const int count = tile->value;
    asc::std::destroy_at(tile);
    return count;
}
}

__global__ void uninitialized_construct_using_allocator_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uninitialized_construct_using_allocator_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
