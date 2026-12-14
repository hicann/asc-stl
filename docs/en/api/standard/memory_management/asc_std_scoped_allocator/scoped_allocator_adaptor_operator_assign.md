# asc::std::scoped_allocator_adaptor::`operator=`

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

Header: `<asc/std/scoped_allocator>`.

`asc::std::scoped_allocator_adaptor::operator=` updates the object through the selected assignment overload and returns the specified result.

Standard semantics reference: [cppreference `scoped_allocator`](https://en.cppreference.com/w/cpp/header/scoped_allocator).

## Function Prototype

Member of: [`scoped_allocator_adaptor`](scoped_allocator_adaptor.md). The following describes only the implicitly declared assignment forms; whether they are defined as deleted, whether they are constexpr, and their exception specifications are all determined by the C++ special-member rules of the outer and inner allocators.

```cpp
scoped_allocator_adaptor& operator=(const scoped_allocator_adaptor& other);
scoped_allocator_adaptor& operator=(scoped_allocator_adaptor&& other);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The source adaptor; its outer and inner allocator states are copied or moved, while the element storage itself is not relocated in this operation. |

## Return Value

| Return type | Description |
| --- | --- |
| `scoped_allocator_adaptor&` | Returns `*this`. |

## Constraints

- The assignment special members assign item by item from the outer base class and the inner allocators according to the C++ implicit declaration rules; availability, constant evaluation, and exception specifications depend on these members.
- This operation does not read propagation traits to select the container element allocator, and does not move or copy any allocated elements.

## Example

### SIMD programming: Rebind an idle pool chain by assignment

Copy and move assignment occur while the chains have no outstanding allocations. Check both resource identities afterward. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/scoped_allocator>
#include "c_api/asc_simd.h"
#include <asc/std/cstddef>
#include <asc/std/utility>

namespace scoped_allocator_adaptor_operator_assign_tile_simd_detail {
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
    Scope target(inner, outer);
    target = scope;
    const bool copied = target == scope;
    Scope alternate(inner, inner);
    target = asc::std::move(alternate);
    return copied && target.outer_allocator() == inner && target.inner_allocator().outer_allocator() == inner ? a + b : -1;
}
}

__global__ __vector__ void scoped_allocator_adaptor_operator_assign_tile_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = scoped_allocator_adaptor_operator_assign_tile_simd_detail::tile_count(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Rebind an idle pool chain by assignment

Copy and move assignment occur while the chains have no outstanding allocations. Check both resource identities afterward. Threads compute independent element counts for two tiles. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each has its own scratch area. Input contains two nonnegative lengths per tile. Pool wraps two caller-provided elements and admits one outstanding reservation at a time.

```cpp
#include <asc/std/scoped_allocator>
#include <asc/std/cstddef>
#include <asc/std/utility>
#include "simt_api/asc_simt.h"

namespace scoped_allocator_adaptor_operator_assign_tile_simt_detail {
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
    Scope target(inner, outer);
    target = scope;
    const bool copied = target == scope;
    Scope alternate(inner, inner);
    target = asc::std::move(alternate);
    return copied && target.outer_allocator() == inner && target.inner_allocator().outer_allocator() == inner ? a + b : -1;
}
}

__global__ void scoped_allocator_adaptor_operator_assign_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = scoped_allocator_adaptor_operator_assign_tile_simt_detail::tile_count(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [`asc::std::scoped_allocator_adaptor`](scoped_allocator_adaptor.md)
- [API list for this header](asc_std_scoped_allocator.md)
