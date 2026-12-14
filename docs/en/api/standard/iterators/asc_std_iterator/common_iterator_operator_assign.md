# asc::std::common_iterator::`operator=`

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

`asc::std::common_iterator::operator=` updates the object through the selected assignment overload and returns the specified result.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::common_iterator`](common_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside common_iterator.
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator& operator=(common_iterator&&) = default;
```

### Prototype 2

```cpp
// Excerpt of the declaration inside common_iterator.
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator& operator=(const common_iterator&) = default;
```

### Prototype 3

```cpp
// Excerpt of the declaration inside common_iterator.
template<class I2, class S2,
    enable_if_t<convertible_to<const I2&, Iter> && convertible_to<const S2&, Sent> &&
        assignable_from<Iter&, const I2&> && assignable_from<Sent&, const S2&>, int> = 0>
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator& operator=(const common_iterator<I2, S2>& other);
```

The converting assignment shows the C++17 and Device form; Host C++20 expresses the same condition with `requires` and declares it `constexpr`. The macro `CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20` is `constexpr` in C++20 and above and empty in C++17.

## Parameters

| Parameter | Description |
| --- | --- |
| `I2` | The source iterator type for conversion; it must be convertible-constructible and assignable to `Iter`. |
| `S2` | The source sentinel type for conversion; it must be convertible-constructible and assignable to `Sent`. |

In the converting assignment, `other` is the input source object. The source parameters of the first two special assignment members are unnamed in the declaration; they perform move or copy assignment, respectively.

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `common_iterator<Iter, Sent> &` | Returns a reference to the updated current object; assignment or compound operations can continue on it. |
| Prototype 2 | `common_iterator<Iter, Sent> &` | Returns a reference to the updated current object; assignment or compound operations can continue on it. |
| Prototype 3 | `common_iterator<Iter, Sent> &` | Returns a reference to the updated current object; assignment or compound operations can continue on it. |

## Constraints

- `Iter` and `Sent` are distinct types and must satisfy the pairing requirements of input/output iterators and sentinels; the adaptor stores one of the two states.
- Dereference, arrow access, and increment can only act on an object that currently holds an iterator for which the operation is valid, not on the sentinel state.
- The adaptor does not own the underlying range; the pointed-to objects must remain valid during access.

## Example

### SIMD programming: Traverse a tile using a separate sentinel

The counted iterator tracks four samples. The sentinel marks completion, and common_iterator can give both positions one representation. The assignment invokes the adaptor assignment operation shown on this page. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [30].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace common_iterator_operator_assign_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    Common copy{};
    copy = last;
    copy = first;
    using ConstIt = asc::std::counted_iterator<const int*>;
    asc::std::common_iterator<ConstIt, asc::std::default_sentinel_t> converted(asc::std::default_sentinel);
    converted = copy;
    if (*converted != *first) { return -1; }
    first = copy;
    int total = 0;
    while (first != last) { total += *first; ++first; }
    return total;
}
}

__global__ __vector__ void common_iterator_operator_assign_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += common_iterator_operator_assign_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += common_iterator_operator_assign_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Traverse a tile using a separate sentinel

The counted iterator tracks four samples. The sentinel marks completion, and common_iterator can give both positions one representation. The assignment invokes the adaptor assignment operation shown on this page. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,14].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace common_iterator_operator_assign_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    Common copy{};
    copy = last;
    copy = first;
    using ConstIt = asc::std::counted_iterator<const int*>;
    asc::std::common_iterator<ConstIt, asc::std::default_sentinel_t> converted(asc::std::default_sentinel);
    converted = copy;
    if (*converted != *first) { return -1; }
    first = copy;
    int total = 0;
    while (first != last) { total += *first; ++first; }
    return total;
}
}

__global__ void common_iterator_operator_assign_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = common_iterator_operator_assign_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::common_iterator`](common_iterator.md)
- [API list for this header](asc_std_iterator.md)
