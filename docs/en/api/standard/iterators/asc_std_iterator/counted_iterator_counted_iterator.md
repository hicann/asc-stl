# asc::std::counted_iterator::counted_iterator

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

`asc::std::counted_iterator::counted_iterator` initializes a `counted_iterator` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::counted_iterator`](counted_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside counted_iterator.
template<class I2 = Iter, enable_if_t<is_default_constructible_v<I2>, int> = 0>
constexpr counted_iterator();
```

### Prototype 2

```cpp
// Excerpt of the declaration inside counted_iterator.
constexpr counted_iterator(Iter value, difference_type count) noexcept(is_nothrow_move_constructible_v<Iter>);
```

### Prototype 3

```cpp
// Excerpt of the declaration inside counted_iterator.
template<class I2, enable_if_t<is_convertible_v<const I2&, Iter>, int> = 0>
constexpr counted_iterator(const counted_iterator<I2>& other) noexcept(is_nothrow_constructible_v<Iter, const I2&>);
```

The above are the C++17 and Device selection forms; Host C++20 expresses the corresponding conditions with `requires`, and the default constructor is defaulted.

## Parameters

| Parameter | Description |
| --- | --- |
| `I2` | The selection parameter for the default constructor defaults to `Iter`; for the converting constructor it is the source underlying iterator type. |

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The current underlying iterator; from this position there must be `count` valid elements. |
| `count` | Input | The number of remaining elements, which must be non-negative; 0 means an empty counted range. |
| `other` | Input | The source counted iterator for conversion, copying both its current position and remaining count. |

## Return Value

No return value.

## Constraints

- `Iter` must satisfy the traversal capabilities required by this operation; the adaptor does not own the underlying range.
- `count()` gives the number of elements remaining from the current position; dereference and increment require the remaining count to be greater than 0.
- The underlying position after the shift and the corresponding count must be valid and must not go beyond the actually valid range.

## Example

### SIMD programming: Read samples within the valid tile count

Read two logical positions in the tile and combine them with weights one and two. A zero remaining count marks the end. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [25].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace counted_iterator_counted_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::counted_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ __vector__ void counted_iterator_counted_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += counted_iterator_counted_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += counted_iterator_counted_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Read samples within the valid tile count

Read two logical positions in the tile and combine them with weights one and two. A zero remaining count marks the end. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [10,15].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace counted_iterator_counted_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::counted_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ void counted_iterator_counted_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = counted_iterator_counted_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
