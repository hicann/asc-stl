# asc::std::reverse_iterator::reverse_iterator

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

`asc::std::reverse_iterator::reverse_iterator` initializes a `reverse_iterator` object with the constructor forms listed on this page.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::reverse_iterator`](reverse_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside reverse_iterator.
constexpr explicit reverse_iterator(Iter value) noexcept(is_nothrow_copy_constructible_v<Iter>);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside reverse_iterator.
template<class It = Iter, enable_if_t<is_default_constructible_v<It>, int> = 0>
constexpr reverse_iterator() noexcept(is_nothrow_default_constructible_v<It>);
```

### Prototype 3

```cpp
// Excerpt of the declaration inside reverse_iterator.
template<class Other, enable_if_t<!is_same_v<Other, Iter> && is_convertible_v<const Other&, Iter>, int> = 0>
constexpr reverse_iterator(const reverse_iterator<Other>& other)
    noexcept(noexcept(Iter(declval<const Other&>())));
```

The exception condition of the converting constructor uses an equivalent public expression to indicate whether the underlying conversion throws.

## Parameters

| Parameter | Description |
| --- | --- |
| `It` | The selected type for default construction, defaulting to the enclosing class's `Iter`; it must be default constructible. |
| `Other` | The underlying iterator type of the conversion source adaptor; it must satisfy the conversion condition of the prototype. |

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The wrapped underlying iterator; the stored iterator must remain valid in subsequent operations. |
| `other` | Input | The conversion source adaptor; this object is constructed from its underlying iterator. |

## Return Value

No return value.

## Constraints

- The underlying iterator must support bidirectional traversal; random-access members additionally require the underlying iterator to support the corresponding offset or subscript operations.
- The reverse iterator accesses the element before `base()`; dereference or arrow access requires that previous position to be valid.
- The adaptor does not own the underlying range; the lifetime of returned references or pointers is bound by the underlying object.

## Example

### SIMD programming: Read tile samples in reverse order

Read two logical positions in the tile and combine them with weights one and two. The first reverse element precedes the underlying end pointer. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [23].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace reverse_iterator_reverse_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::reverse_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ __vector__ void reverse_iterator_reverse_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += reverse_iterator_reverse_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += reverse_iterator_reverse_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Read tile samples in reverse order

Read two logical positions in the tile and combine them with weights one and two. The first reverse element precedes the underlying end pointer. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [13,10].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace reverse_iterator_reverse_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::reverse_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ void reverse_iterator_reverse_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = reverse_iterator_reverse_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
