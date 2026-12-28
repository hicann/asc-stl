# asc::std::ranges::subrange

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

Header: `<asc/std/ranges>`.

`asc::std::ranges::subrange` lazily observes, filters, combines, or transforms an input range; the underlying storage is still managed by the caller.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

The declaration summary keeps the public default arguments; the types and member operations must still satisfy the conditions below.

```cpp
namespace asc::std::ranges {
template<class Iter, class Sent = Iter,
    subrange_kind Kind = sized_sentinel_for<Sent, Iter>
        ? subrange_kind::sized : subrange_kind::unsized>
class subrange;
}
```

## Constraints

- In host-only builds with a standard library, ASC-STL supports structured bindings. The two names receive the iterator and sentinel by value. Advancing the bound iterator leaves the start of the subrange unchanged. Decomposing an lvalue or const subrange requires a copyable iterator.
- Iter must satisfy input_or_output_iterator, and Sent must satisfy sentinel_for<Sent, Iter>.
- When Sent and Iter satisfy sized_sentinel_for, Kind must be sized; otherwise either the sized form storing the count or the unsized form can be selected.
- The default is Sent=Iter, and the default Kind is computed from sized_sentinel_for; C++17 and C++20 currently share this choice.
- subrange stores the iterator, the sentinel, and the necessary count, and does not take ownership of the underlying elements; its validity is limited by the actual element storage.

## Example

### SIMT programming: Read a subrange bounded by the valid length

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_subrange {
asc_stl_lib_api int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::subrange<int*> view(data, data + length);
    int result = 0;
    int weight = 1;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_subrange(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_subrange::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD programming: Gather vector tiles from candidate row indices

Each vector core receives two valid nonnegative source row indices representable as int. Choose the second candidate and copy eight contiguous floats into the current output row.

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_subrange_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    int order[] = {static_cast<int>(indices[2 * row]), static_cast<int>(indices[2 * row + 1])};
    using Row = asc::std::ranges::subrange<int*>;
    Row choices(order, order + 2);
    const int selected = *choices.next(1).begin();
    const auto first = static_cast<asc::std::size_t>(selected) * width;
    __ubuf__ float values[width];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * width, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
