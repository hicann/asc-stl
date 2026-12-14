# asc::std::vector::`operator[]`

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

`asc::std::vector::operator[]` accesses the specified element when the caller guarantees the index is valid.

Standard semantics reference: [cppreference `vector`](https://en.cppreference.com/w/cpp/header/vector).

## Function Prototype

Member of: [`asc::std::vector`](vector.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::vector; template parameters and other members are provided by the owning class.
const_reference operator[](size_type index) const noexcept;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::vector; template parameters and other members are provided by the owning class.
reference operator[](size_type index) noexcept;
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `index` | Input | Subscript of the element to access, starting from 0; this interface performs no bounds checking, and the caller must guarantee index < size(). |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `index` | Input | Subscript of the element to access, starting from 0; this interface performs no bounds checking, and the caller must guarantee index < size(). |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `const_reference` | Returns a reference or proxy value to the element at the specified index; the index must be valid. |
| Prototype 2 | `reference` | Returns a reference or proxy value to the element at the specified index; the index must be valid. |

## Constraints

- The subscript must satisfy `index < size()`; this interface performs no bounds checking, and out-of-range access has undefined behavior.
- The returned reference does not extend the element's lifetime; the original reference is invalidated after the storage is freed or reallocated or the corresponding element is destroyed.

## Example

Each thread reads four channel widths from one row. Zero marks a disabled channel. The caller provides a separate RowStorage-aligned workspace of at least count × sizeof(RowStorage) bytes, with room for four widths per row. Add one padding element to the first enabled channel and read its actual width through the const vector. An empty row yields zero. Rows [0,4,0,3], [1,0,2,0], [0,0,0,0] produce [5, 2, 0].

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

__global__ void widths_operator_subscript(const int* input, int* output, unsigned char* workspace, unsigned count)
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
    if (lengths.empty()) {
        output[row] = 0;
        return;
    }
    ++lengths[0];
    const Lengths& padded = lengths;
    output[row] = padded[0];
}
```

The corresponding complete project uses `C++17` and has been verified by Host compilation and execution.

Complete example source: [explicit_allocator_vector.cpp](../../../../../../examples/standard/explicit_allocator_vector/main.cpp).

## Related APIs

- [`asc::std::vector`](vector.md)
- [API list for this header](asc_std_vector.md)
