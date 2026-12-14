# asc::std::ranges::data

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

`asc::std::ranges::data` obtains the address of the first element from an lvalue contiguous range; the returned pointer does not own the underlying storage.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

This name is a public constant function object; the object's implementation type does not constitute an interface commitment. The following is the call form; omitted optional parameters are governed by the constraints of each prototype.

```cpp
namespace asc::std::ranges {
data(range);
} // namespace asc::std::ranges
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `range` | Input | The input range to be accessed or transformed; borrowed results are bound by its lifetime. |

## Return Value

Returns a pointer to the first element of the contiguous range; its validity is bound by the input range.

| Call form | Return type |
| --- | --- |
| Array | `T*` |
| Other lvalue ranges | Result type of member `data()` or `ranges::begin(range)` |

## Constraints

- Supports arrays and user-defined ranges; does not support initializer_list expressions formed only of braces.
- The current implementation accepts only lvalue ranges.
- The caller must keep the underlying range valid while the result is in use.

## Example

### SIMT programming: Read boundaries or statistics of a valid row

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Return the last valid sample or zero for an empty row. Input [2,0,−4,3] with valid length three yields -4.

```cpp
#include <asc/std/ranges>

namespace row_data {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    const auto* samples = asc::std::ranges::data(view);
    return length == 0 ? 0 : samples[length - 1];
}
}

__global__ void process_data(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_data::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD programming: Gather vector tiles from candidate row indices

Each vector core receives two valid nonnegative source row indices representable as int. Choose the second candidate and copy eight contiguous floats into the current output row.

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_data_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    int order[] = {static_cast<int>(indices[2 * row]), static_cast<int>(indices[2 * row + 1])};
    using Row = asc::std::ranges::subrange<int*>;
    Row choices(order, order + 2);
    const int selected = asc::std::ranges::data(choices)[1];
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
