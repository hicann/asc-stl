# asc::std::counted_iterator::`operator++`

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

`asc::std::counted_iterator::operator++` advances the current iterator or count by one step.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::counted_iterator`](counted_iterator.md).

```cpp
// Excerpt of the declaration inside counted_iterator; the class template parameters and the remaining members are provided by the enclosing class.
constexpr counted_iterator& operator++();
```

The postfix increment has only one member template; the following two conditional branches are mutually exclusive:

```cpp
// Excerpt of the declaration inside counted_iterator.
#if CANN_ASC_STL_DETAIL_HAS_EXCEPTIONS() && !CANN_ASC_STL_DETAIL_HAS_CXX20()
template<class I2 = Iter>
auto operator++(int);
#else
template<class I2 = Iter>
constexpr auto operator++(int);
#endif
```

## Parameters

The prefix form takes no parameters. In the postfix form, the `int` is a placeholder parameter that distinguishes the syntax, usually written as `iterator++`.

| Parameter | Description |
| --- | --- |
| `I2` | The selection type for the postfix form, defaulting to the enclosing class's `Iter`; it is usually provided by the default value. |

## Return Value

The prefix form returns a reference to the current adaptor after the increment. The postfix form returns a copy of the `counted_iterator` from before the increment when the underlying type satisfies the forward iterator requirements; otherwise it returns the result of the underlying `current_++`, whose type is determined by the underlying iterator.

After success, both forms move the current position forward by one and decrease the remaining count by 1. The non-forward branch with exception support restores the original count if the underlying postfix increment throws an exception.

## Constraints

- `Iter` must satisfy the traversal capabilities required by this operation; the adaptor does not own the underlying range.
- `count()` gives the number of elements remaining from the current position; dereference and increment require the remaining count to be greater than 0.
- The underlying position after the shift and the corresponding count must be valid and must not go beyond the actually valid range.

## Example

### SIMD programming: Read samples within the valid tile count

Read two logical positions in the tile and combine them with weights one and two. A zero remaining count marks the end. Postincrement and preincrement expose the positions used by the following operation. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [25].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace counted_iterator_operator_increment_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    auto previous = first++;
    auto next = ++first;
    return *previous + 2 * (*next);
}
}

__global__ __vector__ void counted_iterator_operator_increment_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += counted_iterator_operator_increment_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += counted_iterator_operator_increment_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Read samples within the valid tile count

Read two logical positions in the tile and combine them with weights one and two. A zero remaining count marks the end. Postincrement and preincrement expose the positions used by the following operation. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,9].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace counted_iterator_operator_increment_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    auto previous = first++;
    auto next = ++first;
    return *previous + 2 * (*next);
}
}

__global__ void counted_iterator_operator_increment_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = counted_iterator_operator_increment_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::counted_iterator`](counted_iterator.md)
- [API list for this header](asc_std_iterator.md)
