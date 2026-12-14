# asc::std::vector::allocator_type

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

`asc::std::vector::allocator_type` identifies the allocator type used by the current object.

Standard semantics reference: [cppreference `vector`](https://en.cppreference.com/w/cpp/header/vector).

## Declaration

Member of: [`asc::std::vector`](vector.md).

```cpp
// Excerpt of the declaration inside class asc::std::vector; template parameters and other members are provided by the owning class.
using allocator_type = Allocator;
```

## Constraints

- This alias is the container's template parameter `Allocator`; reading the type itself performs no allocation.
- For the conditions required to call allocator and element operations, see the owning type [vector](vector.md).

## Example

Each thread reads four channel widths from one row. Zero marks a disabled channel. The caller provides a separate RowStorage-aligned workspace of at least count × sizeof(RowStorage) bytes, with room for four widths per row. Locate this row’s workspace through the allocator and report the first packed width, or zero for an empty row. Rows [0,4,0,3], [1,0,2,0], [0,0,0,0] produce [4, 1, 0].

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

__global__ void widths_allocator_type(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    Lengths::allocator_type arena = lengths.get_allocator();
    output[row] = lengths.empty() ? 0 : arena.row->slots[0];
}
```

The corresponding complete project uses `C++17` and has been verified by Host compilation and execution.

Complete example source: [explicit_allocator_vector.cpp](../../../../../../examples/standard/explicit_allocator_vector/main.cpp).

## Related APIs

- [`asc::std::vector`](vector.md)
- [API list for this header](asc_std_vector.md)
