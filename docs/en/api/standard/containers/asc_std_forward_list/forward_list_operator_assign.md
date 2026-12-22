# asc::std::forward_list::`operator=`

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

Header: `<asc/std/forward_list>`.

`asc::std::forward_list::operator=` transfers nodes from the source list and returns a reference to the destination list.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `forward_list`](https://en.cppreference.com/w/cpp/header/forward_list).

## Function Prototype

Member of: [`asc::std::forward_list`](forward_list.md).

```cpp
// Excerpt of the declaration inside class asc::std::forward_list; template parameters and other members are provided by the owning class.
forward_list<T, Allocator>& operator=(forward_list<T, Allocator>&& other) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | Source list for move assignment. The destination clears its nodes and takes over the source nodes, leaving the source empty. Self-move assignment leaves the list unchanged. |

## Return Value

| Return type | Description |
| --- | --- |
| `forward_list<T, Allocator> &` | Returns a reference to the updated current object, which can continue to be used in assignment or compound operations. |

## Constraints

- In Host and AI Core SIMT programming, forward_list<T,A> is constructed with an explicit GM arena allocator.
- empty/front/begin/end.
- push_front/emplace_front/pop_front/clear.
- Move construction/assignment, where iterators obtained before the move continue traversing the target's nodes, and destruction.
- Only the domains where capacity is sufficient and values/allocators do not throw.
- Host and AI Core SIMT programming.

## Example

Build one reverse traversal log per thread from four signed tile IDs. Ignore zero and prepend the magnitude of each nonzero ID. Supply RowArena-aligned GM workspace of at least count × sizeof(RowArena) bytes. Bind each row to separate allocation storage and report the first tile for dispatch, or zero for an empty row. Rows [-3,5,0,2], [0,0,0,0], [1,-4,-2,0] produce [2, 0, 2].

```cpp
#include <asc/std/forward_list>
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
using Queue = asc::std::forward_list<int, RowAllocator<int>>;

__global__ void tiles_operator_assign(const int* input, int* output, unsigned char* workspace, unsigned count)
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
            tasks.push_front(tile);
        }
    }
    Queue dispatch{RowAllocator<int>{arena}};
    dispatch = static_cast<Queue&&>(tasks);
    output[row] = dispatch.empty() ? 0 : dispatch.front();
}
```

## Related APIs

- [`asc::std::forward_list`](forward_list.md)
- [API list for this header](asc_std_forward_list.md)
