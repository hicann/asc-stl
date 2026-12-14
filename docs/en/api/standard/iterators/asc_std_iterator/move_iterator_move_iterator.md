# asc::std::move_iterator::move_iterator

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

Header: `<asc/std/iterator>`.

`asc::std::move_iterator::move_iterator` initializes a `move_iterator` object with the constructor forms listed on this page.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::move_iterator`](move_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside move_iterator.
constexpr explicit move_iterator(Iter iterator) noexcept(is_nothrow_move_constructible_v<Iter>);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside move_iterator.
template<class It = Iter, enable_if_t<is_default_constructible_v<It>, int> = 0>
constexpr move_iterator() noexcept(is_nothrow_default_constructible_v<It>);
```

### Prototype 3

```cpp
// Excerpt of the declaration inside move_iterator.
template<class Other, enable_if_t<!is_same_v<Other, Iter> && convertible_to<const Other&, Iter>, int> = 0>
constexpr move_iterator(const move_iterator<Other>& other)
    noexcept(is_nothrow_convertible_v<const Other&, Iter>);
```

The above is the selection form used by C++17 and the device side; Host C++20 expresses the same default construction and conversion conditions with `requires`.

## Parameters

| Parameter | Description |
| --- | --- |
| `It` | The selected type for default construction, defaulting to the enclosing class's `Iter`; it must be default constructible. |
| `Other` | The underlying iterator type of the conversion source adaptor; it must satisfy the conversion condition of the prototype. |

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `iterator` | Input | The wrapped underlying iterator; the stored iterator must remain valid in subsequent operations. |
| `other` | Input | The conversion source adaptor; this object is constructed from its underlying iterator. |

## Return Value

No return value.

## Constraints

- The underlying iterator must support the operations on this page; decrement requires bidirectional traversal, and offsets and subscripts require the corresponding random-access operations.
- The adaptor does not own the underlying elements; dereference accesses the element through `asc::std::iter_move`, and moved-from values follow the conventions of the element type.
- Dereference, arrow, and subscript access must point to valid elements; the lifetime of returned references or pointers is bound by the underlying object.

## Example

### SIMD programming: Read tile samples through a move iterator

Read two logical positions in the tile and combine them with weights one and two. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [25].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace move_iterator_move_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::move_iterator<int*>;
    Cursor first = asc::std::move_iterator<int*>(row + 0);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::move_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ __vector__ void move_iterator_move_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += move_iterator_move_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += move_iterator_move_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Read tile samples through a move iterator

Read two logical positions in the tile and combine them with weights one and two. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [10,15].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace move_iterator_move_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::move_iterator<int*>;
    Cursor first = asc::std::move_iterator<int*>(row + 0);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::move_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ void move_iterator_move_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = move_iterator_move_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
