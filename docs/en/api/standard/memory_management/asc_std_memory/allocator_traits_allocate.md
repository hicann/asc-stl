# asc::std::allocator_traits::allocate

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

`asc::std::allocator_traits::allocate` requests object storage from the caller-provided allocator.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

Member of: [`asc::std::allocator_traits`](allocator_traits.md).

### Prototype 1

```cpp
// Declaration excerpt from inside the asc::std::allocator_traits class; template parameters and other members are provided by the enclosing class.
static constexpr pointer allocate(allocator_type& allocator, size_type count);
```

### Prototype 2

```cpp
// Declaration excerpt from inside the asc::std::allocator_traits class; template parameters and other members are provided by the enclosing class.
static constexpr pointer allocate(allocator_type& allocator, size_type count, const_void_pointer hint);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `allocator` | Input/Output | The allocator responsible for allocating and releasing object storage. |
| `count` | Input | The number of elements the requested storage must hold; storage is requested for count value_type objects. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `allocator` | Input/Output | The allocator responsible for allocating and releasing object storage. |
| `count` | Input | The number of elements the requested storage must hold; storage is requested for count value_type objects. |
| `hint` | Input | A locality hint address, usually taken from a pointer previously returned by the same allocator; may be null, and the allocator may ignore it. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `pointer` | Returns the storage address obtained from the allocator; must be released according to the corresponding allocator's rules. |
| Prototype 2 | `pointer` | Returns the storage address obtained from the allocator; must be released according to the corresponding allocator's rules. |

## Constraints

- Requests uninitialized storage for `count` `value_type` objects from the given allocator; no elements are constructed.
- The hint form passes `hint` when the allocator accepts it; otherwise the hint is ignored and the single-argument `allocate` is called.
- The quantity, execution location, allocation-failure behavior, and subsequent release rules are governed by the allocator.

## Example

### SIMD programming: Manage tile scratch storage

First request storage with a hint from a resource whose allocator has no hint overload. Release it and use the no-hint overload to obtain the same slot. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace allocator_traits_allocate_record_simd_detail {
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

__aicore__ int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> pool{words, &reserved};
    using Traits = asc::std::allocator_traits<Pool<int>>;
    int* p = Traits::allocate(pool, 2, static_cast<const void*>(words));
    Traits::construct(pool, p, a);
    Traits::construct(pool, p + 1, b);
    const int result = p[0] + p[1];
    Traits::destroy(pool, p + 1);
    Traits::destroy(pool, p);
    Traits::deallocate(pool, p, 2);
    int* next = Traits::allocate(pool, 1);
    const bool reused = next == words;
    Traits::deallocate(pool, next, 1);
    return reused && reserved == 0 ? result : -1;
}
}

__global__ __vector__ void allocator_traits_allocate_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = allocator_traits_allocate_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT programming: Manage tile scratch storage

First request storage with a hint from a resource whose allocator has no hint overload. Release it and use the no-hint overload to obtain the same slot. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace allocator_traits_allocate_record_simt_detail {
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

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> pool{words, &reserved};
    using Traits = asc::std::allocator_traits<Pool<int>>;
    int* p = Traits::allocate(pool, 2, static_cast<const void*>(words));
    Traits::construct(pool, p, a);
    Traits::construct(pool, p + 1, b);
    const int result = p[0] + p[1];
    Traits::destroy(pool, p + 1);
    Traits::destroy(pool, p);
    Traits::deallocate(pool, p, 2);
    int* next = Traits::allocate(pool, 1);
    const bool reused = next == words;
    Traits::deallocate(pool, next, 1);
    return reused && reserved == 0 ? result : -1;
}
}

__global__ void allocator_traits_allocate_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = allocator_traits_allocate_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [`asc::std::allocator_traits`](allocator_traits.md)
- [API list for this header](asc_std_memory.md)
