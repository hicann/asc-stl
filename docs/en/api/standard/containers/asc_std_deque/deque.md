# asc::std::deque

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

Header: `<asc/std/deque>`.

`asc::std::deque` accesses and modifies elements sequentially at both ends.

Standard semantics reference: [cppreference `deque`](https://en.cppreference.com/w/cpp/header/deque).

## Declaration

```cpp
namespace asc::std {
template<class T, class Allocator> class deque;
} // namespace asc::std
```

## Constraints

- Explicit-allocator construction of deque<T,A>.
- The current implementation holds up to 16 elements. Popping at either end makes a slot available for insertion at either end. Inserting into a full deque throws `std::length_error` on the Host and calls `asc::std::terminate()` on the device.
- empty/size/front/back/`operator[]` and the random-access iteration core.
- References to existing elements remain stable when a new end block is allocated.
- clear/destruction.
- Only the domains where capacity is sufficient and exceptions are not thrown.

## Example

### SIMT

Build one work queue per thread from four signed tile IDs. Ignore zero, prepend the magnitude of each negative ID as urgent work, and append positive IDs in arrival order. Supply RowArena-aligned GM workspace of at least count × sizeof(RowArena) bytes. Encode traversal order as decimal digits. The example IDs are in [1,9]. Rows [-3,5,0,2], [0,0,0,0], [1,-4,-2,0] produce [352, 0, 241].

```cpp
#include <asc/std/deque>
#include <asc/std/cstddef>

struct RowArena {
    alignas(16) unsigned char bytes[512];
    asc::std::size_t next;
    unsigned live;
};

template <class T>
struct RowAllocator {
    using value_type = T;
    using pointer = T*;
    using size_type = asc::std::size_t;
    template <class U>
    struct rebind { using other = RowAllocator<U>; };

    RowArena* row;
    CANN_ASC_STL_API explicit RowAllocator(RowArena* r) : row(r) {}
    template <class U>
    CANN_ASC_STL_API RowAllocator(const RowAllocator<U>& other) : row(other.row) {}
    CANN_ASC_STL_API T* allocate(size_type n) noexcept
    {
        static_assert(alignof(T) <= alignof(RowArena));
        const auto start = (row->next + alignof(T) - 1) & ~(alignof(T) - 1);
        if (start > sizeof(row->bytes) || n > (sizeof(row->bytes) - start) / sizeof(T)) {
            return nullptr;
        }
        row->next = start + n * sizeof(T);
        ++row->live;
        return reinterpret_cast<T*>(row->bytes + start);
    }
    CANN_ASC_STL_API void deallocate(T*, size_type) noexcept { --row->live; }
};
using Queue = asc::std::deque<int, RowAllocator<int>>;

__global__ void tiles_class(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* arena = ::new (workspace + row * sizeof(RowArena)) RowArena{};
    Queue tasks{RowAllocator<int>{arena}};
    for (unsigned col = 0; col < 4; ++col) {
        const int tile = input[4 * row + col];
        if (tile < 0) {
            tasks.push_front(-tile);
        } else if (tile > 0) {
            tasks.push_back(tile);
        }
    }
    int digest = 0;
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        digest = digest * 10 + *it;
    }
    output[row] = digest;
}
```

### SIMD

Each core uses a local arena. Negative IDs are urgent work prepended by magnitude and positive IDs are appended. Broadcast the first pending ID to eight consumer shards. Align the output to 32 bytes. Rows [-3,5,0,2], all zeros, and [1,-4,-2,0] yield eight copies of 3, 0 and 2 respectively.

```cpp
#include <asc/std/deque>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

struct RowArena {
    alignas(16) unsigned char bytes[512];
    asc::std::size_t next;
    unsigned live;
};

template <class T>
struct RowAllocator {
    using value_type = T;
    using pointer = T*;
    using size_type = asc::std::size_t;
    template <class U>
    struct rebind { using other = RowAllocator<U>; };

    RowArena* row;
    CANN_ASC_STL_API explicit RowAllocator(RowArena* r) : row(r) {}
    template <class U>
    CANN_ASC_STL_API RowAllocator(const RowAllocator<U>& other) : row(other.row) {}
    CANN_ASC_STL_API T* allocate(size_type n) noexcept
    {
        static_assert(alignof(T) <= alignof(RowArena));
        const auto start = (row->next + alignof(T) - 1) & ~(alignof(T) - 1);
        if (start > sizeof(row->bytes) || n > (sizeof(row->bytes) - start) / sizeof(T)) {
            return nullptr;
        }
        row->next = start + n * sizeof(T);
        ++row->live;
        return reinterpret_cast<T*>(row->bytes + start);
    }
    CANN_ASC_STL_API void deallocate(T*, size_type) noexcept { --row->live; }
};
using Queue = asc::std::deque<int, RowAllocator<int>>;

__simd_vf__ inline void publish_tile(__ubuf__ int* dst, int id)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t ids;
    asc_duplicate_scalar(ids, id, mask);
    asc_storealign(dst, ids, mask);
}

__global__ __vector__ void publish_next_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    RowArena arena{};
    Queue tasks{RowAllocator<int>{&arena}};
    for (unsigned col = 0; col < 4; ++col) {
        const int tile = input[4 * row + col];
        if (tile < 0) {
            tasks.push_front(-tile);
        } else if (tile > 0) {
            tasks.push_back(tile);
        }
    }
    __ubuf__ int ids[8];
    publish_tile(ids, tasks.empty() ? 0 : tasks.front());
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, ids, sizeof(ids));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_deque.md)
