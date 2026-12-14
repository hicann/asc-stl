# asc::std::scoped_allocator_adaptor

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

`asc::std::scoped_allocator_adaptor` holds an outer allocator and optional inner allocators, and delegates storage allocation and release to the outer allocator. The current `construct` constructs the object directly with the passed arguments and does not perform the standard uses-allocator recursive argument injection.

## Declaration

The primary template is listed first, followed by the two partial specializations without and with inner allocators.

```cpp
namespace asc::std {
template<class OuterAllocator, class... InnerAllocators>
class scoped_allocator_adaptor;

template<class OuterAllocator>
class scoped_allocator_adaptor<OuterAllocator>;

template<class OuterAllocator, class FirstInner, class... RestInner>
class scoped_allocator_adaptor<OuterAllocator, FirstInner, RestInner...>;
}
```

## Constraints

- `OuterAllocator` must itself provide `value_type`, `pointer`, `size_type`, `difference_type`, and the members needed for rebinding; this class does not fill in these names with `allocator_traits`.
- `allocate`, `deallocate`, and `max_size` directly use the outer allocator's corresponding operations. The inner allocators can be queried through `inner_allocator()`.
- `construct` only forwards the arguments given by the caller; it does not automatically pass `allocator_arg` or inner allocators, and does not recursively process pairs.
- The full standard propagation traits, recursive copy selection, and hint-allocation overloads are not provided. Members of the same name inherited from the outer allocator carry only the semantics of that outer type itself.
- Device-side use requires the allocators and element operations to be valid and non-throwing at the corresponding execution location.

## Example

### SIMD programming: Reserve tile metadata and payload separately

The outer and inner pools reserve different slots. The example constructs, reads and releases both. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/scoped_allocator>
#include "c_api/asc_simd.h"
#include <asc/std/cstddef>

namespace scoped_allocator_adaptor_tile_simd_detail {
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
    auto* p = scope.allocate(1);
    auto& nested = scope.inner_allocator();
    auto* q = nested.allocate(1);
    scope.construct(p, a);
    nested.construct(q, b);
    const int result = *p + *q;
    nested.destroy(q);
    nested.deallocate(q, 1);
    scope.destroy(p);
    scope.deallocate(p, 1);
    return result;
}
}

__global__ __vector__ void scoped_allocator_adaptor_tile_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = scoped_allocator_adaptor_tile_simd_detail::tile_count(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Reserve tile metadata and payload separately

The outer and inner pools reserve different slots. The example constructs, reads and releases both. Threads compute independent element counts for two tiles. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each has its own scratch area. Input contains two nonnegative lengths per tile. Pool wraps two caller-provided elements and admits one outstanding reservation at a time.

```cpp
#include <asc/std/scoped_allocator>
#include <asc/std/cstddef>
#include "simt_api/asc_simt.h"

namespace scoped_allocator_adaptor_tile_simt_detail {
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
    auto* p = scope.allocate(1);
    auto& nested = scope.inner_allocator();
    auto* q = nested.allocate(1);
    scope.construct(p, a);
    nested.construct(q, b);
    const int result = *p + *q;
    nested.destroy(q);
    nested.deallocate(q, 1);
    scope.destroy(p);
    scope.deallocate(p, 1);
    return result;
}
}

__global__ void scoped_allocator_adaptor_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = scoped_allocator_adaptor_tile_simt_detail::tile_count(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_scoped_allocator.md)
