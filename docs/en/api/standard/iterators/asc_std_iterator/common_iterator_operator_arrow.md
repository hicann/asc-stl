# asc::std::common_iterator::`operator-`>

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

`asc::std::common_iterator::operator->` returns a pointer that can be used to access members of the pointed-to object.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::common_iterator`](common_iterator.md).

```cpp
// Excerpt of the declaration inside common_iterator; the class template parameters and the remaining members are provided by the enclosing class.
// C++17 and Device selection form; Host C++20 expresses the same condition with requires.
template<class I2 = Iter,
    enable_if_t<indirectly_readable<const I2> &&
        (__common_iterator_detail::__ci_has_const_arrow<I2> ||
         is_reference_v<iter_reference_t<I2>> ||
         constructible_from<iter_value_t<I2>, iter_reference_t<I2>>), int> = 0>
constexpr decltype(auto) operator->() const;
```

The auxiliary test in the definition excerpt checks whether the underlying const iterator can directly provide arrow access; the other branches obtain the address from the reference or construct a value proxy.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `I2` | The member selection type, defaulting to the enclosing class's `Iter`; it must satisfy the expression or traversal requirements of this prototype. |

## Return Value

| Return type | Description |
| --- | --- |
| `decltype(auto)` | Returns a pointer through which members of the currently pointed-to object can be accessed. |

## Constraints

- Library assertions check for an active iterator before access or increment. A sentinel can still be used in comparisons.
- `Iter` and `Sent` are distinct types and must satisfy the pairing requirements of input/output iterators and sentinels; the adaptor stores one of the two states.
- Dereference, arrow access, and increment can only act on an object that currently holds an iterator for which the operation is valid, not on the sentinel state.
- The adaptor does not own the underlying range; the pointed-to objects must remain valid during access.
- The underlying const iterator must be indirectly readable and must provide member access through its own arrow, the reference obtained by dereference, or a constructible value proxy.

## Example

### SIMD programming: Traverse a tile using a separate sentinel

The counted iterator tracks four samples. The sentinel marks completion, and common_iterator can give both positions one representation. The arrow operation accesses the current element. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [7].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace common_iterator_operator_arrow_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    return first != last ? *first.operator->() : -1;
}
}

__global__ __vector__ void common_iterator_operator_arrow_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += common_iterator_operator_arrow_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += common_iterator_operator_arrow_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Traverse a tile using a separate sentinel

The counted iterator tracks four samples. The sentinel marks completion, and common_iterator can give both positions one representation. The arrow operation accesses the current element. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [6,1].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace common_iterator_operator_arrow_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    return first != last ? *first.operator->() : -1;
}
}

__global__ void common_iterator_operator_arrow_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = common_iterator_operator_arrow_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::common_iterator`](common_iterator.md)
- [API list for this header](asc_std_iterator.md)
