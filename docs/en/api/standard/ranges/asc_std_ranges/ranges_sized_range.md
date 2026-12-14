# asc::std::ranges::sized_range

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

`asc::std::ranges::sized_range` checks the following range conditions: satisfies range, and calling ranges::size on an lvalue of T is valid; the count query satisfies the complexity and result semantics of that range.

In C++17, an `inline constexpr bool` variable template of the same name is provided; in C++20 and above with concepts enabled, a native concept is provided. Both forms can be used in `static_assert`, and in C++17 it can also be used with `enable_if`. Constrained template parameters, `requires`, and constraint subsumption still require C++20 language support.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

In C++17, this public name is an inline constexpr bool variable template; in C++20 with concepts enabled, it is a native concept. The following queries its boolean value under the same public name and does not redeclare the interface; satisfies_sized_range is only an example query name.

```cpp
template<class T>
inline constexpr bool satisfies_sized_range = asc::std::ranges::sized_range<T>;
```

## Constraints

- Satisfies range, and calling ranges::size on an lvalue of T is valid; the count query satisfies the complexity and result semantics of that range.
- The same-named boolean template in C++17 can be used in static_assert or SFINAE; native concept syntax and constraint subsumption require the corresponding C++20 language capabilities.
- The compile-time condition being satisfied still requires users to comply with iterator validity, complexity, and the corresponding semantic requirements.

## Example

### SIMT programming: Select a row operation supported by its range

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_sized_range {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    static_assert(asc::std::ranges::sized_range<Row>);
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

__global__ void process_sized_range(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_sized_range::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD programming: Gather vector tiles from candidate row indices

Each vector core receives two valid nonnegative source row indices representable as int. Choose the second candidate and copy eight contiguous floats into the current output row.

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_sized_range_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    int order[] = {static_cast<int>(indices[2 * row]), static_cast<int>(indices[2 * row + 1])};
    using Row = asc::std::ranges::subrange<int*>;
    Row choices(order, order + 2);
    static_assert(asc::std::ranges::sized_range<Row>);
    const int selected = order[choices.size() - 1];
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
