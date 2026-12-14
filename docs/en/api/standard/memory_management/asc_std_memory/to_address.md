# asc::std::to_address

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

`asc::std::to_address` converts a raw or custom pointer to the underlying raw address.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class Pointer> constexpr auto to_address(const Pointer& pointer) noexcept -> decltype(::asc::std::__to_address(pointer));
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class T> constexpr T* to_address(T* pointer) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Pointer` | The pointer or pointer-like type whose underlying raw address is to be obtained. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | Provides the object reference used by "converting a raw or custom pointer to the underlying raw address"; the referenced object must be valid for the duration of the call. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of object being constructed, destroyed, or managed. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | The pointer or pointer-like object whose raw object address is to be obtained; does not dereference the pointed-to object and does not transfer its ownership. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `auto` | Returns the raw address corresponding to the input pointer or pointer-like object. |
| Prototype 2 | `T*` | Returns the raw address corresponding to the input pointer or pointer-like object. |

## Constraints

- Raw pointers and user-defined fancy pointers are supported; the interface itself allocates no memory.

## Example

### SIMD programming: Resolve a tile handle

A caller-defined Handle stores the tile pointer. pointer_traits can infer its element type from the first template argument. Both lengths belong to the same array. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace to_address_record_simd_detail {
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

__global__ __vector__ void to_address_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = to_address_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

namespace to_address_record_simt_detail {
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

__global__ void to_address_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = to_address_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
