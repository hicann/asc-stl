# asc::std::common_iterator::common_iterator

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

`asc::std::common_iterator::common_iterator` initializes a `common_iterator` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`asc::std::common_iterator`](common_iterator.md).

### Prototype 1

```cpp
// Excerpt of the declaration inside common_iterator.
template<class I2 = Iter, enable_if_t<default_initializable<I2>, int> = 0>
constexpr common_iterator() noexcept(is_nothrow_default_constructible_v<Iter>);
```

### Prototype 2

```cpp
// Excerpt of the declaration inside common_iterator.
constexpr common_iterator(Iter value) noexcept(is_nothrow_move_constructible_v<Iter>);
```

### Prototype 3

```cpp
// Excerpt of the declaration inside common_iterator.
constexpr common_iterator(Sent value) noexcept(is_nothrow_move_constructible_v<Sent>);
```

### Prototype 4

```cpp
// Excerpt of the declaration inside common_iterator.
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator(common_iterator&&) = default;
```

### Prototype 5

```cpp
// Excerpt of the declaration inside common_iterator.
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator(const common_iterator&) = default;
```

### Prototype 6

```cpp
// Excerpt of the declaration inside common_iterator.
template<class I2, class S2, enable_if_t<convertible_to<const I2&, Iter> && convertible_to<const S2&, Sent>, int> = 0>
constexpr common_iterator(const common_iterator<I2, S2>& other) noexcept(
    is_nothrow_constructible_v<Iter, const I2&> && is_nothrow_constructible_v<Sent, const S2&>);
```

The default constructor and converting constructor show the selection form used by C++17 and Device; Host C++20 uses an equivalent `requires` condition. `CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20` is `constexpr` in C++20 and above and empty in C++17.

## Parameters

| Parameter | Description |
| --- | --- |
| `I2` | Defaults to `Iter` for the default constructor; for the converting constructor it is the source iterator type. |
| `S2` | The source sentinel type for conversion; it must be convertible-constructible to `Sent`. |

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | An iterator or sentinel. After construction only the corresponding one of the two states is stored; the underlying range must remain valid. |
| `other` | Input | The source common iterator for conversion, constructed according to its currently stored state. |

The source parameters of the copy and move constructors are unnamed in the declaration; they copy or move the stored state, respectively.

## Return Value

No return value.

## Constraints

- `Iter` and `Sent` are distinct types and must satisfy the pairing requirements of input/output iterators and sentinels; the adaptor stores one of the two states.
- Dereference, arrow access, and increment can only act on an object that currently holds an iterator for which the operation is valid, not on the sentinel state.
- The adaptor does not own the underlying range; the pointed-to objects must remain valid during access.

## Example

### SIMD programming: Traverse a tile using a separate sentinel

The counted iterator tracks four samples. The sentinel marks completion, and common_iterator can give both positions one representation. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [30].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace common_iterator_common_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    Common empty{};
    Common copy(first);
    Common moved(asc::std::move(copy));
    using ConstIt = asc::std::counted_iterator<const int*>;
    asc::std::common_iterator<ConstIt, asc::std::default_sentinel_t> converted(first);
    if (empty != last || *moved != *converted) { return -1; }
    first = moved;
    int total = 0;
    while (first != last) { total += *first; ++first; }
    return total;
}
}

__global__ __vector__ void common_iterator_common_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += common_iterator_common_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += common_iterator_common_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Traverse a tile using a separate sentinel

The counted iterator tracks four samples. The sentinel marks completion, and common_iterator can give both positions one representation. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,14].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/utility>
#include "simt_api/asc_simt.h"

namespace common_iterator_common_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    Common empty{};
    Common copy(first);
    Common moved(asc::std::move(copy));
    using ConstIt = asc::std::counted_iterator<const int*>;
    asc::std::common_iterator<ConstIt, asc::std::default_sentinel_t> converted(first);
    if (empty != last || *moved != *converted) { return -1; }
    first = moved;
    int total = 0;
    while (first != last) { total += *first; ++first; }
    return total;
}
}

__global__ void common_iterator_common_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = common_iterator_common_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
