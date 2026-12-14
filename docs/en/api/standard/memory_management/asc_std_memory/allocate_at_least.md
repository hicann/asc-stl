# asc::std::allocate_at_least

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

`asc::std::allocate_at_least` asks the allocator to allocate memory for at least n objects and returns an `allocation_result` containing the pointer and the actual capacity; the capacity is not less than the requested value.

Standard semantics reference: [cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory).

## Function Prototype

```cpp
namespace asc::std {
template<class Alloc> [[nodiscard]] constexpr allocation_result<typename allocator_traits<Alloc>::pointer>
allocate_at_least(Alloc& __alloc, size_t __n);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Alloc` | The allocator type used for this allocation; must satisfy the allocation and quantity conventions of allocator_traits. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `__alloc` | Input/Output | The allocator object; must remain valid for the duration of the call, and the storage it allocates is managed according to that allocator's release rules. |
| `__n` | Input | The requested number of elements, in objects; must be within the range the allocator can handle. |

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::allocation_result<typename asc::std::allocator_traits<Alloc>::pointer>` | Returns the allocated address ptr and the actual number of elements that fit, count; count is not less than the requested quantity. |

## Constraints

- Both C++17 and C++20 prefer calling an available `allocate_at_least` member and keep the actual capacity it returns; when no matching member exists, `allocate` is called and the requested quantity is returned as the capacity.
- The allocator must satisfy the allocation and release conventions, and the capacity returned by the member must not be less than the requested quantity. The caller is responsible for releasing the obtained storage as required by the allocator.
- Whether execution on the device side is possible, whether device memory is allocated, and the error behavior are determined by the specific allocator. This template provides no implicit dynamic allocation on the device side.
- `constexpr` does not guarantee that an arbitrary allocator can allocate storage during constant evaluation.

## Example

### SIMD programming: Use the returned allocation capacity

The plain allocator requests one element and the fallback reports one. The allocator with a custom allocate_at_least rounds the request up to two elements. Use the returned pointer and count to construct both values and return the actual capacity. The resulting count determines how many input elements to publish for the row.

Assign one vector core per row. Each input and output row occupies eight integers (32 bytes). The separate buffers start on 32-byte boundaries. Store two nonnegative lengths per row in lengths, with a sum of at most eight. For [5,3] the core transfers all 32 bytes. For [1,2] it transfers the first 12 bytes, and for [0,0] it skips the row. Other output elements retain their previous values.

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace allocate_at_least_record_simd_detail {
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

__global__ __vector__ void allocate_at_least_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = allocate_at_least_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

The plain allocator requests one element and the fallback reports one. The allocator with a custom allocate_at_least rounds the request up to two elements. Use the returned pointer and count to construct both values and return the actual capacity. Each thread writes the valid length of its tile. Input [4,3,5,1] gives [7,6].

Launch enough threads to cover tiles. Each thread manages its own local storage. Each tile takes two adjacent nonnegative lengths. Use separate input and output buffers.

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace allocate_at_least_record_simt_detail {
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

__global__ void allocate_at_least_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = allocate_at_least_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_memory.md)
