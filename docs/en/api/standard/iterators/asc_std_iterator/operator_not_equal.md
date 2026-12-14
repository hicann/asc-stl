# `asc::std::operator!=` (move_iterator overload) (Function template)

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

The expression `sentinel != iterator` is provided by `<asc/std/iterator>`; it is the reversed inequality comparison between a move sentinel and a move iterator. The interface follows the semantics of the corresponding C++ standard facility; ASC-STL's language modes and call positions are governed by the declaration on this page.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

The explicit overload below is used in compatibility branches. C++20 Host supports the same comparison expression through equality operator rewriting.

```cpp
namespace asc::std {
template<class Iter, class Sentinel, asc::std::enable_if_t<sentinel_for<Sentinel, Iter> && __move_iter_comparable<Iter, Sentinel>, int> = 0> constexpr bool operator!=(const move_sentinel<Sentinel>& sentinel, const move_iterator<Iter>& iterator);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Iter` | The underlying iterator type. |
| `Sentinel` | The end sentinel type paired with Iter. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `sentinel` | Input | The object reference participating in the operation; the referenced object must remain valid during the call. |
| `iterator` | Input | The object reference participating in the operation; the referenced object must remain valid during the call. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | true when the underlying iterator differs from the sentinel. |

## Constraints

- Use `sentinel != iterator`. The underlying iterator and sentinel must be comparable; the result negates equality.
- C++20 Host does not expose an explicitly named reverse `operator!=` call. Use the operator expression above.

## Example

### SIMD programming: Check a tile endpoint

Use the tile bounds to distinguish live samples from the one-past position. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [30].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace operator_not_equal_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    auto first = asc::std::make_move_iterator(row);
    asc::std::move_sentinel<int*> last(row + 4);
    int total = 0;
    while (last != first) {
        total += *first;
        ++first;
    }
    return total;
}
}

__global__ __vector__ void operator_not_equal_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += operator_not_equal_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += operator_not_equal_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Check a tile endpoint

Use the tile bounds to distinguish live samples from the one-past position. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,14].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace operator_not_equal_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    auto first = asc::std::make_move_iterator(row);
    asc::std::move_sentinel<int*> last(row + 4);
    int total = 0;
    while (last != first) {
        total += *first;
        ++first;
    }
    return total;
}
}

__global__ void operator_not_equal_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = operator_not_equal_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
