# asc::std::iterator_traits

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

`asc::std::iterator_traits` obtains the corresponding iterator property types at compile time.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Declaration

```cpp
namespace asc::std {
template<class Iter, class = void>
struct iterator_traits;
}
```

The primary template allows the second template parameter to be omitted. For iterators that provide the five legacy associated types, the traits copy their nested types; when the selection condition is not satisfied, the primary template may be empty. Object pointers have the following partial specialization:

```cpp
namespace asc::std {
template<class T>
struct iterator_traits<T*, enable_if_t<is_object_v<T>>> {
    using difference_type = ptrdiff_t;
    using value_type = remove_cv_t<T>;
    using pointer = T*;
    using reference = T&;
    using iterator_category = random_access_iterator_tag;
    using iterator_concept = contiguous_iterator_tag;
};
}
```

The object-pointer specialization accepts ordinary pointers and Device GM/UB object pointers. `pointer` and `reference` preserve the original address space; `void*` and function pointers do not match this specialization.

## Constraints

- Provides the C++20 public iterator concepts and traits interfaces.

## Example

### SIMD programming: Process a tile using iterator capabilities

Use the pointer, difference, reference and value types to access the two boundary samples. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [12].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace iterator_traits_tile_simd_detail {
struct StridedCursor {
    using difference_type = short;
    using value_type = int;
    using pointer = int*;
    using reference = int&;
    using iterator_category = asc::std::input_iterator_tag;
};

__aicore__ int tile_score(int (&row)[4])
{
    using Strided = asc::std::iterator_traits<StridedCursor>;
    static_assert(asc::std::is_same_v<Strided::difference_type, short>);
    static_assert(asc::std::is_same_v<Strided::iterator_category, asc::std::input_iterator_tag>);
    using Info = asc::std::iterator_traits<int*>;
    Info::pointer first = row;
    Info::difference_type count = 4;
    Info::reference left = *first;
    Info::value_type right = first[count - 1];
    return left + right;
}
}

__global__ __vector__ void iterator_traits_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += iterator_traits_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += iterator_traits_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Process a tile using iterator capabilities

Use the pointer, difference, reference and value types to access the two boundary samples. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [9,3].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace iterator_traits_tile_simt_detail {
struct StridedCursor {
    using difference_type = short;
    using value_type = int;
    using pointer = int*;
    using reference = int&;
    using iterator_category = asc::std::input_iterator_tag;
};

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Strided = asc::std::iterator_traits<StridedCursor>;
    static_assert(asc::std::is_same_v<Strided::difference_type, short>);
    static_assert(asc::std::is_same_v<Strided::iterator_category, asc::std::input_iterator_tag>);
    using Info = asc::std::iterator_traits<int*>;
    Info::pointer first = row;
    Info::difference_type count = 4;
    Info::reference left = *first;
    Info::value_type right = first[count - 1];
    return left + right;
}
}

__global__ void iterator_traits_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = iterator_traits_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
