# asc::std::uses_allocator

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

Header: `<asc/std/memory>`, `<asc/std/tuple>`.

`asc::std::uses_allocator` determines at compile time whether a type accepts construction with a specified allocator.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Declaration

### Prototype 1

```cpp
namespace asc::std {
template<class T, class Allocator> struct uses_allocator;
} // namespace asc::std
```

This prototype corresponds to the headers: `<asc/std/memory>`, `<asc/std/tuple>`.

### Prototype 2

```cpp
namespace asc::std {
template<class... T, class Allocator> struct uses_allocator<asc::std::tuple<T...>, Allocator>;
} // namespace asc::std
```

This prototype corresponds to the headers: `<asc/std/memory>`, `<asc/std/tuple>`.

## Constraints

- The ordinary primary template yields `true` when `T::allocator_type` exists and the source allocator is convertible to that type; otherwise it yields `false`.
- The public specialization for `tuple` yields `true`; this type trait does not actually construct objects or guarantee that any constructor is available.

## Example

### SIMD programming: Construct a tile position from its resource offset

Check that the record declares a compatible allocator_type before constructing it with the resource. A plain int yields false. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uses_allocator_record_simd_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    __aicore__ Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

__aicore__ int valid_length(int a, int b)
{
    static_assert(asc::std::uses_allocator<Count, Resource>::value);
    static_assert(!asc::std::uses_allocator_v<int, Resource>);
    const Resource region{a};
    Count tile(asc::std::allocator_arg, region, b);
    return tile.value;
}
}

__global__ __vector__ void uses_allocator_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uses_allocator_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

Check that the record declares a compatible allocator_type before constructing it with the resource. A plain int yields false. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uses_allocator_record_simt_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    CANN_ASC_STL_SIMT_API Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    static_assert(asc::std::uses_allocator<Count, Resource>::value);
    static_assert(!asc::std::uses_allocator_v<int, Resource>);
    const Resource region{a};
    Count tile(asc::std::allocator_arg, region, b);
    return tile.value;
}
}

__global__ void uses_allocator_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uses_allocator_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
