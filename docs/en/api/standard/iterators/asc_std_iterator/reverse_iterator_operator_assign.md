# asc::std::reverse_iterator::`operator=`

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

`asc::std::reverse_iterator::operator=` updates the object through the selected assignment overload and returns the specified result.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`reverse_iterator`](reverse_iterator.md). The following keeps the real participation conditions of the converting assignment; this SFINAE form applies in both language modes.

```cpp
template<class U, enable_if_t<!is_same_v<U, Iter> && is_convertible_v<const U&, Iter>
    && is_assignable_v<Iter&, const U&>, int> = 0>
constexpr reverse_iterator& operator=(const reverse_iterator<U>& other) noexcept(is_nothrow_assignable_v<Iter&, const U&>);
```

Same-type special member assignment follows the C++ implicit declaration rules.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `U` | The source iterator type; it must satisfy the conversion or assignment condition of the current adaptor. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The source of the converting assignment, with the parameter being a const reference; the stored underlying state must satisfy the conversion and assignment conditions given by the prototype. |

## Return Value

| Return type | Description |
| --- | --- |
| `reverse_iterator&` | Updates the target from the reversed base position stored in the source and returns *this; the source remains valid. |

## Constraints

- The underlying iterator must support bidirectional traversal; random-access members additionally require the underlying iterator to support the corresponding offset or subscript operations.
- The reverse iterator accesses the element before `base()`; dereference or arrow access requires that previous position to be valid.
- The adaptor does not own the underlying range; the lifetime of returned references or pointers is bound by the underlying object.

## Example

### SIMD programming: Read tile samples in reverse order

Read two logical positions in the tile and combine them with weights one and two. The first reverse element precedes the underlying end pointer. The assignment invokes the adaptor assignment operation shown on this page. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [23].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace reverse_iterator_operator_assign_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    asc::std::reverse_iterator<const int*> view;
    view = first;
    return *view + 2 * view[1];
}
}

__global__ __vector__ void reverse_iterator_operator_assign_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += reverse_iterator_operator_assign_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += reverse_iterator_operator_assign_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Read tile samples in reverse order

Read two logical positions in the tile and combine them with weights one and two. The first reverse element precedes the underlying end pointer. The assignment invokes the adaptor assignment operation shown on this page. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [13,10].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace reverse_iterator_operator_assign_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    asc::std::reverse_iterator<const int*> view;
    view = first;
    return *view + 2 * view[1];
}
}

__global__ void reverse_iterator_operator_assign_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = reverse_iterator_operator_assign_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::reverse_iterator`](reverse_iterator.md)
- [API list for this header](asc_std_iterator.md)
