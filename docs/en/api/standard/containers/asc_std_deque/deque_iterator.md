# asc::std::deque::iterator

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

`asc::std::deque::iterator` is the iterator type for traversing the elements of the corresponding container.

Standard semantics reference: [cppreference `deque`](https://en.cppreference.com/w/cpp/header/deque).

## Declaration

Member of: [`asc::std::deque`](deque.md).

```cpp
// Excerpt of the declaration inside class asc::std::deque; template parameters and other members are provided by the owning class.
class iterator;
```

## Constraints

- The iterator supports prefix and postfix decrement. `it--` returns the iterator before decrement. Both `n + it` and `it + n` identify the same element or the past-the-end position.
- Iterator arithmetic must stay in `[begin(), end()]`. Only iterators in `[begin(), end())` are dereferenceable. Subtraction and ordering require the same container. Library assertions check these conditions when enabled.
- Explicit-allocator construction of deque<T,A>.
- push/emplace/pop_front/back within a bounded block map.
- empty/size/front/back/`operator[]` and the random-access iteration core.
- References to existing elements remain stable when a new end block is allocated.
- clear/destruction.
- Only the domains where capacity is sufficient and exceptions are not thrown.

## Example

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

__global__ void tiles_iterator(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    for (Queue::iterator it = tasks.begin(); it != tasks.end(); ++it) {
        digest = digest * 10 + *it;
    }
    output[row] = digest;
}
```

## Related APIs

- [`asc::std::deque`](deque.md)
- [API list for this header](asc_std_deque.md)
