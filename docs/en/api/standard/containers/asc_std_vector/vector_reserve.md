# asc::std::vector::reserve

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

`asc::std::vector::reserve` requests storage capacity for at least the specified number of elements.

Standard semantics reference: [cppreference `vector`](https://en.cppreference.com/w/cpp/header/vector).

## Function Prototype

Member of: [`asc::std::vector`](vector.md).

```cpp
// Excerpt of the declaration inside class asc::std::vector; template parameters and other members are provided by the owning class.
void reserve(size_type requested);
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `requested` | Input | Requested minimum capacity in elements; when greater than the current capacity(), the storage is reallocated so that capacity is not less than this value, otherwise the capacity is unchanged; must not exceed max_size(). |

## Return Value

No return value.

## Constraints

- `T` must be constructible from `T&&` and destructible to satisfy the compilation requirements of the current implementation's element relocation; this type requirement applies even when no growth occurs this time.
- No allocation happens when `requested <= capacity()`; otherwise new storage is allocated and the original elements are relocated element by element.
- A successful growth does not change `size()`, but it invalidates pointers, references, and iterators into the original storage.
- On Host, `std::bad_alloc` is thrown when the allocator returns a null pointer; exceptions thrown by the allocator or by element move construction propagate. On the device side, the related operations must be callable and must not throw, allocation must be guaranteed to succeed, and allocation failure terminates execution.

## Example

Each thread reads four channel widths from one row. Zero marks a disabled channel. The caller provides a separate RowStorage-aligned workspace of at least count × sizeof(RowStorage) bytes, with room for four widths per row. Reserve all four slots before the scan so insertion never needs a second allocation. Report the sum of enabled widths. Rows [0,4,0,3], [1,0,2,0], [0,0,0,0] produce [7, 3, 0].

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

__global__ void widths_reserve(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    int width = 0;
    for (int length : lengths) {
        width += length;
    }
    output[row] = width;
}
```

The corresponding complete project uses `C++17` and has been verified by Host compilation and execution.

Complete example source: [explicit_allocator_vector.cpp](../../../../../../examples/standard/explicit_allocator_vector/main.cpp).

## Related APIs

- [`asc::std::vector`](vector.md)
- [API list for this header](asc_std_vector.md)
