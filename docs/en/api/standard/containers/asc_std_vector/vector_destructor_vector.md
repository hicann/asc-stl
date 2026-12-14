# asc::std::vector::~vector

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

`asc::std::vector::~vector` destroys the `vector` object and ends its lifetime.

Standard semantics reference: [cppreference `vector`](https://en.cppreference.com/w/cpp/header/vector).

## Function Prototype

```cpp
~vector();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

- The destructor destroys all live elements and then frees the storage with the saved allocator; element destruction and allocator deallocation must not throw.
- After destruction completes, pointers, references, and iterators to the original elements are invalidated.
- When destroying on the device side, element destruction and allocator deallocation must be available in the corresponding programming mode.

## Example

Each thread reads four channel widths from one row. Zero marks a disabled channel. The caller provides a separate RowStorage-aligned workspace of at least count × sizeof(RowStorage) bytes, with room for four widths per row. Scope the first packing pass so the vector destructor releases the row’s slots before the next stage. Report the enabled count when the storage is free. Rows [0,4,0,3], [1,0,2,0], [0,0,0,0] produce [2, 2, 0].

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

__global__ void widths_destructor_vector(const int* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    auto* storage = ::new (workspace + row * sizeof(RowStorage)) RowStorage{};
    int channels = 0;
    {
        Lengths lengths{RowAllocator{storage}};
        lengths.reserve(4);
        for (unsigned c = 0; c < 4; ++c) {
            const int width = input[4 * row + c];
            if (width > 0) {
                lengths.push_back(width);
            }
        }
        channels = static_cast<int>(lengths.size());
    }
    output[row] = storage->used ? -1 : channels;
}
```

The corresponding complete project uses `C++17` and has been verified by Host compilation and execution.

Complete example source: [explicit_allocator_vector.cpp](../../../../../../examples/standard/explicit_allocator_vector/main.cpp).

## Related APIs

- [API list for this header](asc_std_vector.md)
