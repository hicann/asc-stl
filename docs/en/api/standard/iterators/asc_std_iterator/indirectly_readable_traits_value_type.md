# asc::std::indirectly_readable_traits::value_type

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

`asc::std::indirectly_readable_traits::value_type` identifies the value type of the element or result.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Declaration

`value_type` appears only when the readable object type can be determined. The actual selection rules are as follows:

| Input type | `value_type` |
| --- | --- |
| Pointer to object `T*` | `remove_cv_t<T>` |
| Array `T[N]` or `T[]` | The type after removing one array level and the element cv-qualification |
| Class with only the `value_type` member | The object type of that member after removing cv-qualification |
| Class with only the `element_type` member | The object type of that member after removing cv-qualification |
| Class with both members | The object type is provided only if the two are the same after removing cv-qualification; otherwise there is no `value_type` |

The selected result can be queried through the public type:

```cpp
using pointer_value = asc::std::indirectly_readable_traits<int*>::value_type;
using array_value = asc::std::indirectly_readable_traits<const int[3]>::value_type;
```

Other types, or branches where the object type cannot be determined, do not provide this member.

## Constraints

- Provides the C++20 public iterator concepts and traits interfaces.

## Example

### SIMD programming: Process a tile using iterator capabilities

Use the indicated associated type or indirect read to combine the first and last samples. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [12].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace indirectly_readable_traits_value_type_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using FromArray = asc::std::indirectly_readable_traits<const int[4]>::value_type;
    using FromPointer = asc::std::indirectly_readable_traits<const int*>::value_type;
    struct Channel { using element_type = const int; };
    using FromChannel = asc::std::indirectly_readable_traits<Channel>::value_type;
    static_assert(asc::std::is_same_v<FromArray, FromChannel>);
    const FromPointer first = row[0];
    return first + row[3];
}
}

__global__ __vector__ void indirectly_readable_traits_value_type_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += indirectly_readable_traits_value_type_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += indirectly_readable_traits_value_type_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Process a tile using iterator capabilities

Use the indicated associated type or indirect read to combine the first and last samples. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [9,3].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace indirectly_readable_traits_value_type_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using FromArray = asc::std::indirectly_readable_traits<const int[4]>::value_type;
    using FromPointer = asc::std::indirectly_readable_traits<const int*>::value_type;
    struct Channel { using element_type = const int; };
    using FromChannel = asc::std::indirectly_readable_traits<Channel>::value_type;
    static_assert(asc::std::is_same_v<FromArray, FromChannel>);
    const FromPointer first = row[0];
    return first + row[3];
}
}

__global__ void indirectly_readable_traits_value_type_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = indirectly_readable_traits_value_type_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [`asc::std::indirectly_readable_traits`](indirectly_readable_traits.md)
- [API list for this header](asc_std_iterator.md)
