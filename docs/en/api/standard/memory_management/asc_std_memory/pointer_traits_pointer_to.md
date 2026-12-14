# asc::std::pointer_traits::pointer_to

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

`asc::std::pointer_traits::pointer_to` constructs, from an object reference, a pointer compatible with the current pointer traits.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

Member of: [`asc::std::pointer_traits`](pointer_traits.md). The following declaration summaries show only the forms callable when `element_type` is not `void`, omitting the non-callable placeholder parameter types.

```cpp
// In-class declaration summary for pointer_traits<P>.
static constexpr pointer pointer_to(element_type& value);
```

```cpp
// In-class declaration summary for pointer_traits<T*>.
static constexpr pointer pointer_to(element_type& value) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | A reference to the object whose address is used to construct the pointer; the returned pointer points to that object. |

## Return Value

| Return type | Description |
| --- | --- |
| `pointer` | Returns the corresponding pointer type pointing to the given object. |

## Constraints

- Raw pointers and user-defined fancy pointers are supported; the interface itself allocates no memory, and the returned pointer's usable period is limited by the lifetime of the referenced object.
- The wrapper function can be used in constant evaluation in both C++17 and C++20; a custom pointer's `pointer_to`, construction, and return types must also satisfy the corresponding constant-expression requirements.
- The custom-pointer form delegates to that pointer type's static `pointer_to`, whose exception behavior is determined by the concrete implementation; the raw-pointer specialization is `noexcept`.

## Example

### SIMD programming: Resolve a tile handle

A caller-defined Handle stores the tile pointer. pointer_traits can infer its element type from the first template argument. Both lengths belong to the same array. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace pointer_traits_pointer_to_record_simd_detail {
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
    auto* second = asc::std::pointer_traits<int*>::pointer_to(lengths[1]);
    return base == asc::std::to_address(lengths) ? base[0] + *second : -1;
}
}

__global__ __vector__ void pointer_traits_pointer_to_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = pointer_traits_pointer_to_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

namespace pointer_traits_pointer_to_record_simt_detail {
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
    auto* second = asc::std::pointer_traits<int*>::pointer_to(lengths[1]);
    return base == asc::std::to_address(lengths) ? base[0] + *second : -1;
}
}

__global__ void pointer_traits_pointer_to_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = pointer_traits_pointer_to_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [`asc::std::pointer_traits`](pointer_traits.md)
- [API list for this header](asc_std_memory.md)
