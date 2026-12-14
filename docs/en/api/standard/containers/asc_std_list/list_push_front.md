# asc::std::list::push_front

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

Header: `<asc/std/list>`.

`asc::std::list::push_front` inserts an element at the beginning of the container.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `list`](https://en.cppreference.com/w/cpp/header/list).

## Function Prototype

Member of: [`asc::std::list`](list.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::list; template parameters and other members are provided by the owning class.
void push_front(T&& value);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::list; template parameters and other members are provided by the owning class.
void push_front(const T& value);
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input/Output | Element value to be inserted at the beginning of the container; the new element is constructed by moving, the iterators and references to existing elements remain valid, and after insertion the source object is in a valid but unspecified moved-from state. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | Element value to be inserted at the beginning of the container; the new element is constructed by copying, the iterators and references to existing elements remain valid, and the source object remains unchanged. |

## Return Value

No return value.

## Constraints

- In Host and AI Core SIMT programming, list<T,A> is constructed with an explicit GM arena allocator.
- empty/size/front/back/begin/end.
- push/emplace/pop_front/back/clear.
- Bidirectional iteration core, move construction/assignment, where iterators obtained before the move continue traversing the target's nodes, and destruction.
- Only the domains where capacity is sufficient and values/allocators do not throw.
- Host and AI Core SIMT programming.

## Example

Build one work queue per thread from four signed tile IDs. Ignore zero, prepend the magnitude of each negative ID as urgent work, and append positive IDs in arrival order. Supply RowArena-aligned GM workspace of at least count × sizeof(RowArena) bytes. This variant prepends every valid ID in arrival order. Report the boundary ID after insertion, or zero if empty. Rows [-3,5,0,2], [0,0,0,0], [1,-4,-2,0] produce [2, 0, 2].

```cpp
#include <asc/std/list>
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
using Queue = asc::std::list<int, RowAllocator<int>>;

__global__ void tiles_push_front(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    output[row] = tasks.empty() ? 0 : tasks.front();
}
```

## Related APIs

- [`asc::std::list`](list.md)
- [API list for this header](asc_std_list.md)
