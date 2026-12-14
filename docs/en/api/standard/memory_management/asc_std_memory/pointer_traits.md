# asc::std::pointer_traits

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

Header: `<asc/std/memory>`.

`asc::std::pointer_traits` provides uniform access to the element type and address operations of pointer-like objects.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Declaration

The first line is the primary template and the second is the raw-pointer partial specialization; the second template parameter is a default selection parameter, and calls usually just write `pointer_traits<Ptr>`.

```cpp
namespace asc::std {
template<class Ptr, class = void> struct pointer_traits;
template<class T> struct pointer_traits<T*>;
}
```

## Constraints

- A raw pointer `T*` directly provides `pointer=T*`, `element_type=T`, `difference_type=ptrdiff_t`, and `rebind<U>=U*`.
- A generic pointer prefers its own `element_type`; if absent, it can be deduced from the first type argument of the `SomePointer<T, Args...>` form. When no element type can be obtained, these members are not provided.
- The generic `difference_type` prefers the pointer type's own member, otherwise it is `ptrdiff_t`; `rebind` prefers the pointer's alias of the same name, otherwise the first type argument of the template form above is replaced.
- No storage is allocated; the pointer returned by `pointer_to` has a usable period limited by the lifetime of the original object.

## Example

### SIMD programming: Resolve a tile handle

A caller-defined Handle stores the tile pointer. pointer_traits can infer its element type from the first template argument. Both lengths belong to the same array. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace pointer_traits_record_simd_detail {
template<class T>
struct Handle {
    T* raw;
    __aicore__ T* operator->() const noexcept { return raw; }
    __aicore__ static Handle pointer_to(T& value) noexcept { return {asc::std::addressof(value)}; }
};

__aicore__ int valid_length(int a, int b)
{
    using Traits = asc::std::pointer_traits<Handle<int>>;
    int lengths[2] = {a, b};
    auto handle = Traits::pointer_to(lengths[0]);
    auto* base = asc::std::to_address(handle);
    return base[0] + base[1];
}
}

__global__ __vector__ void pointer_traits_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = pointer_traits_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Resolve a tile handle

A caller-defined Handle stores the tile pointer. pointer_traits can infer its element type from the first template argument. Both lengths belong to the same array. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace pointer_traits_record_simt_detail {
template<class T>
struct Handle {
    T* raw;
    CANN_ASC_STL_SIMT_API T* operator->() const noexcept { return raw; }
    CANN_ASC_STL_SIMT_API static Handle pointer_to(T& value) noexcept { return {asc::std::addressof(value)}; }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    using Traits = asc::std::pointer_traits<Handle<int>>;
    int lengths[2] = {a, b};
    auto handle = Traits::pointer_to(lengths[0]);
    auto* base = asc::std::to_address(handle);
    return base[0] + base[1];
}
}

__global__ void pointer_traits_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = pointer_traits_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
