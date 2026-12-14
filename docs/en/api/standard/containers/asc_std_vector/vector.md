# asc::std::vector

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

Header: `<asc/std/vector>`.

`asc::std::vector` holds a growable sequence of elements in contiguous storage.

Standard semantics reference: [cppreference `vector`](https://en.cppreference.com/w/cpp/header/vector).

## Declaration

```cpp
namespace asc::std {
template<class T, class Allocator> class vector;
} // namespace asc::std
```

## Constraints

- Construction requires an explicit `Allocator` object; the allocator must be able to provide and free contiguous storage for `T`.
- The subscript passed to `operator[]` must be less than `size()`; the container must be non-empty before calling `front()`, `back()`, or `pop_back()`.
- Insertion may trigger capacity growth; the allocator and the element type must support the corresponding allocation, construction, and move operations. Capacity growth invalidates pointers, references, and iterators into the original storage.
- When used on the device side, the allocator and element operations being called must be available in the corresponding programming mode and must not throw; allocation must be guaranteed to succeed, or sufficient capacity must be reserved beforehand.
- The current move assignment frees the target's original storage, copies the source allocator, and takes over the source storage, leaving the source container empty; it does not select an element-by-element move path based on allocator propagation traits.

## Example

### SIMT

Each thread reads four channel widths from one row. Zero marks a disabled channel. The caller provides a separate RowStorage-aligned workspace of at least count × sizeof(RowStorage) bytes, with room for four widths per row. Collect enabled channel widths and sum them to get the packed output width. Rows [0,4,0,3], [1,0,2,0], [0,0,0,0] produce [7, 3, 0].

```cpp
#include <asc/std/vector>
#include <asc/std/cstddef>

struct RowStorage {
    int slots[4];
    bool used;
};
struct RowAllocator {
    RowStorage* row;
    CANN_ASC_STL_API int* allocate(asc::std::size_t n) noexcept
    {
        if (row->used || n > 4) {
            return nullptr;
        }
        row->used = true;
        return row->slots;
    }
    CANN_ASC_STL_API void deallocate(int*, asc::std::size_t) noexcept
    {
        row->used = false;
    }
};
using Lengths = asc::std::vector<int, RowAllocator>;

__global__ void packed_widths(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    Lengths lengths{RowAllocator{storage}};
    lengths.reserve(4);
    for (unsigned c = 0; c < 4; ++c) {
        const int width = input[4 * row + c];
        if (width > 0) {
            lengths.push_back(width);
        }
    }
    int packed = 0;
    for (int width : lengths) {
        packed += width;
    }
    output[row] = packed;
}
```

### SIMD

Each core reads four channel widths from GM and collects enabled channels in a local four-slot allocator. A vector function broadcasts their combined width into eight downstream shard descriptors. Input rows [0,4,0,3], [1,0,2,0], [0,0,0,0] yield three blocks containing eight copies of 7, 3 and 0 respectively. Align the output to 32 bytes.

```cpp
#include <asc/std/vector>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

struct RowStorage {
    int slots[4];
    bool used;
};
struct RowAllocator {
    RowStorage* row;
    CANN_ASC_STL_API int* allocate(asc::std::size_t n) noexcept
    {
        if (row->used || n > 4) {
            return nullptr;
        }
        row->used = true;
        return row->slots;
    }
    CANN_ASC_STL_API void deallocate(int*, asc::std::size_t) noexcept
    {
        row->used = false;
    }
};
using Lengths = asc::std::vector<int, RowAllocator>;

__simd_vf__ inline void fill_lengths(__ubuf__ int* dst, int width)
{
    unsigned valid = 8;
    vector_bool mask = asc_update_mask_b32(valid);
    vector_int32_t value;
    asc_duplicate_scalar(value, width, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_row_width(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    RowStorage storage{};
    Lengths lengths{RowAllocator{&storage}};
    lengths.reserve(4);
    for (unsigned c = 0; c < 4; ++c) {
        const int width = input[4 * row + c];
        if (width > 0) {
            lengths.push_back(width);
        }
    }
    int total = 0;
    for (int width : lengths) {
        total += width;
    }
    __ubuf__ int metadata[8];
    fill_lengths(metadata, total);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, metadata, sizeof(metadata));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_vector.md)
