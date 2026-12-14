# asc::std::move_sentinel::`operator=`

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

`asc::std::move_sentinel::operator=` updates the object through the selected assignment overload and returns the specified result.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Function Prototype

Member of: [`move_sentinel`](move_sentinel.md). The following keeps the real participation conditions of the converting assignment; C++17 and the device side select it with SFINAE, and Host C++20 selects it with the same requires condition.

```cpp
template<class S2, enable_if_t<assignable_from<Sent&, const S2&>, int> = 0>
constexpr move_sentinel& operator=(const move_sentinel<S2>& other);
```

Same-type special member assignment follows the C++ implicit declaration rules.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `S2` | The type of the source sentinel; it must satisfy the conversion condition to the current sentinel type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The source of the converting assignment, with the parameter being a const reference; the stored underlying state must satisfy the conversion and assignment conditions given by the prototype. |

## Return Value

| Return type | Description |
| --- | --- |
| `move_sentinel&` | Updates the target from the underlying end marker stored in the source and returns *this; the source is not changed by this converting assignment. |

## Constraints

- The sentinel type must support the corresponding construction, conversion, or assignment operations and be comparable with the paired underlying iterator.
- The sentinel does not own the underlying range and cannot be dereferenced; its end marker must remain valid during the comparison.

## Example

### SIMD programming: Check a tile endpoint

Use the tile bounds to distinguish live samples from the one-past position. The assignment invokes the adaptor assignment operation shown on this page. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [30].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace move_sentinel_operator_assign_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    auto first = asc::std::make_move_iterator(row);
    asc::std::move_sentinel<int*> last(row + 4);
    asc::std::move_sentinel<const int*> converted(last), assigned{};
    assigned = last;
    if (assigned.base() != converted.base()) { return -1; }
    int total = 0;
    while (first != last) {
        total += *first;
        ++first;
    }
    return total;
}
}

__global__ __vector__ void move_sentinel_operator_assign_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += move_sentinel_operator_assign_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += move_sentinel_operator_assign_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Check a tile endpoint

Use the tile bounds to distinguish live samples from the one-past position. The assignment invokes the adaptor assignment operation shown on this page. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [16,14].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace move_sentinel_operator_assign_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    auto first = asc::std::make_move_iterator(row);
    asc::std::move_sentinel<int*> last(row + 4);
    asc::std::move_sentinel<const int*> converted(last), assigned{};
    assigned = last;
    if (assigned.base() != converted.base()) { return -1; }
    int total = 0;
    while (first != last) {
        total += *first;
        ++first;
    }
    return total;
}
}

__global__ void move_sentinel_operator_assign_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = move_sentinel_operator_assign_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::move_sentinel`](move_sentinel.md)
- [API list for this header](asc_std_iterator.md)
