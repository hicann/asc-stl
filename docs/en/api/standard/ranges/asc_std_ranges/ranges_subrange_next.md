# asc::std::ranges::subrange::next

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

`asc::std::ranges::subrange::next` returns a new subrange with its start advanced forward.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`subrange`](ranges_subrange.md). SFINAE selection parameters are omitted below. The const lvalue form of next requires `forward_iterator<It>`; prev requires `bidirectional_iterator<It>`; It defaults to Iter. The distance type is ptrdiff_t of the implementation platform.

### Prototype 1

```cpp
template<class It = Iter>
constexpr subrange next(ptrdiff_t amount = 1) const&;
```

### Prototype 2

```cpp
constexpr subrange next(ptrdiff_t amount = 1) &&;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `amount` | Input | The signed position offset, in iterator steps; 1 when omitted. Positive values move forward, and negative values require the underlying iterator to support bidirectional movement. |

## Return Value

Returns the new subrange after the movement; the const lvalue form of next and prev do not change the original object; the rvalue form of next first updates the original object and then moves it out by value.

## Constraints

- Moving in the positive direction stops at the original end; negative movement requires bidirectional_iterator and must not move past the reachable underlying start boundary.
- amount and the conversion to `iter_difference_t<Iter>` must be representable; prev additionally requires negation to be valid.
- The result still borrows the original storage and does not extend the lifetime of the elements.

## Example

### SIMT programming: Read a subrange bounded by the valid length

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -8.

```cpp
#include <asc/std/ranges>

namespace row_subrange_next {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::subrange<int*> view(data, data + length);
    auto tail = view.next(length == 0 ? 0 : 1);
    int result = 0;
    int weight = 1;
    auto it = tail.begin();
    const auto stop = tail.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_subrange_next(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_subrange_next::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD programming: Gather vector tiles from candidate row indices

Each vector core receives two valid nonnegative source row indices representable as int. Choose the second candidate and copy eight contiguous floats into the current output row.

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_subrange_next_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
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

- [`asc::std::ranges::subrange`](ranges_subrange.md)
- [API list for this header](asc_std_ranges.md)
