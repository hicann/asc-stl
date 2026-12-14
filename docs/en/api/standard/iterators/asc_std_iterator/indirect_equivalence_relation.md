# asc::std::indirect_equivalence_relation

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

`asc::std::indirect_equivalence_relation` determines whether a type or expression satisfies the requirements of `indirect_equivalence_relation`.

C++17 provides a same-name `inline constexpr bool` variable template; C++20 and above provide the concept. Both forms can be used in `static_assert`, and in C++17 it can also be used together with `enable_if`. Constrained template parameters, `requires`, and constraint subsumption still require C++20 language support.

Standard semantics reference: [cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator).

## Declaration

The following is an excerpt of the definition; the auxiliary constraints it references are provided by the header. Both the C++17 variable template and the C++20 concept can be used directly in `static_assert`.

### C++20 and above

```cpp
namespace asc::std {
template <class F, class It1, class It2 = It1>
concept indirect_equivalence_relation = indirectly_readable<It1> && indirectly_readable<It2> && copy_constructible<F> &&
    equivalence_relation<F&, iter_value_t<It1>&, iter_value_t<It2>&> &&
    equivalence_relation<F&, iter_value_t<It1>&, iter_reference_t<It2>> &&
    equivalence_relation<F&, iter_reference_t<It1>, iter_value_t<It2>&> &&
    equivalence_relation<F&, iter_reference_t<It1>, iter_reference_t<It2>> &&
    equivalence_relation<F&, iter_common_reference_t<It1>, iter_common_reference_t<It2>>;
}
```

### C++17

```cpp
namespace asc::std {
template <class F, class It1, class It2 = It1>
inline constexpr bool indirect_equivalence_relation = __indirect_binary_predicate_impl<F, It1, It2, 1>;
}
```

## Constraints

- The iterator test is used as a Boolean constant in C++17; beyond the expression conditions checkable at compile time, the semantic requirements of that iterator category must also be satisfied.

## Example

### SIMD programming: Process a tile using iterator capabilities

Count adjacent pairs with the same parity. The vector-core controller sums the tile results. Input [6,2,5,3,1,7,4,2] gives [4].

Launch one vector core with a 32-byte aligned GM input address. MTE2 transfers two records (eight integers) into UB, and the scalar controller waits before consuming them. If one record remains, read its four elements directly. Provide one output integer.

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace indirect_equivalence_relation_tile_simd_detail {
struct SameParity {
    __aicore__ bool operator()(int a, int b) const { return (a & 1) == (b & 1); }
};
template<class It>
__aicore__ int score(It first)
{
    static_assert(asc::std::indirect_equivalence_relation<SameParity, It, It>);
    SameParity fn;
    int result = 0;
    for (unsigned i = 1; i < 4; ++i) { result += fn(first[i - 1], first[i]); }
    return result;
}

__aicore__ int tile_score(int (&row)[4])
{
    return score(row);
}
}

__global__ __vector__ void indirect_equivalence_relation_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += indirect_equivalence_relation_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += indirect_equivalence_relation_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT programming: Process a tile using iterator capabilities

Count adjacent pairs with the same parity. Each thread writes its own tile result. Input [6,2,5,3,1,7,4,2] gives [2,2].

Launch enough threads to cover tiles; each owns a private four-element array. Use the iterators only during the lifetime of that tile’s local data.

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace indirect_equivalence_relation_tile_simt_detail {
struct SameParity {
    CANN_ASC_STL_SIMT_API bool operator()(int a, int b) const { return (a & 1) == (b & 1); }
};
template<class It>
CANN_ASC_STL_SIMT_API int score(It first)
{
    static_assert(asc::std::indirect_equivalence_relation<SameParity, It, It>);
    SameParity fn;
    int result = 0;
    for (unsigned i = 1; i < 4; ++i) { result += fn(first[i - 1], first[i]); }
    return result;
}

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    return score(row);
}
}

__global__ void indirect_equivalence_relation_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = indirect_equivalence_relation_tile_simt_detail::tile_score(row);
    }
}
```

## Related APIs

- [API list for this header](asc_std_iterator.md)
