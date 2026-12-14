# asc::std::counted_iterator::`operator--`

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

`asc::std::counted_iterator::operator--` moves the current iterator or count back by one step.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::counted_iterator`](counted_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside counted_iterator.
template<class I2 = Iter, enable_if_t<bidirectional_iterator<I2>, int> = 0>
constexpr counted_iterator& operator--();
```

### Prototype 2

```cpp
// Excerpt of the declaration inside counted_iterator.
template<class I2 = Iter, enable_if_t<bidirectional_iterator<I2>, int> = 0>
constexpr counted_iterator operator--(int);
```

The above are the C++17 and Device selection forms; Host C++20 expresses the same condition with `requires bidirectional_iterator<I2>`.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `I2` | The member selection type, defaulting to the enclosing class's `Iter`; it must satisfy the expression or traversal requirements of this prototype. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `I2` | The member selection type, defaulting to the enclosing class's `Iter`; it must satisfy the expression or traversal requirements of this prototype. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| unnamed `int` | Input | Placeholder parameter that distinguishes the postfix form, usually written as `iterator--`. |

## Return Value

The prefix form returns a reference to the current adaptor after the operation completes; the postfix form returns by value a copy of the adaptor from before the operation. Decrementing a counted iterator moves the underlying position back by one and increases the remaining count by 1.

## Constraints

- `Iter` must satisfy the traversal capabilities required by this operation; the adaptor does not own the underlying range.
- `count()` gives the number of elements remaining from the current position; dereference and increment require the remaining count to be greater than 0.
- The underlying position after the shift and the corresponding count must be valid and must not go beyond the actually valid range.
- The decrement members participate in overload resolution only when the underlying iterator satisfies the bidirectional iterator requirements.

## Example

### SIMD programming: Read samples within the valid tile count

Read two logical positions in the tile and combine them with weights one and two. A zero remaining count marks the end. Postdecrement preserves the old position and predecrement moves to an earlier logical position. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [25].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace counted_iterator_operator_decrement_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    auto cursor = first + 2;
    auto previous = cursor--;
    --cursor;
    return *cursor + 2 * (*previous);
}
}

__global__ __vector__ void counted_iterator_operator_decrement_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += counted_iterator_operator_decrement_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += counted_iterator_operator_decrement_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Read samples within the valid tile count

Read two logical positions in the tile and combine them with weights one and two. A zero remaining count marks the end. Postdecrement preserves the old position and predecrement moves to an earlier logical position. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,9].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace counted_iterator_operator_decrement_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    auto cursor = first + 2;
    auto previous = cursor--;
    --cursor;
    return *cursor + 2 * (*previous);
}
}

__global__ void counted_iterator_operator_decrement_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = counted_iterator_operator_decrement_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::counted_iterator`](counted_iterator.md)
- [API list for this header](asc_std_iterator.md)
