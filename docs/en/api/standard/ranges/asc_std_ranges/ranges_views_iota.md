# asc::std::ranges::views::iota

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

`asc::std::ranges::views::iota` generates a sequence that increments from a starting value up to a bound.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

This name is a public constant function object; the implementation type of the object does not constitute an interface commitment. The following is the call form; omitted optional arguments follow the constraints of the prototypes.

```cpp
iota(first);
iota(first, bound);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting value of the generated sequence. |
| `bound` | Input | The end bound value of the generated sequence. |

## Return Value

Returns a view of the incrementing sequence from the starting value to the specified bound.

| Call form | Return type |
| --- | --- |
| Start only | `iota_view<Value>` with an unreachable sentinel |
| Start and bound | `iota_view<Value, Bound>` excluding the bound |

## Constraints

- Each computed value must fit the value type. Iterator distances must fit the signed `difference_type`.
- The end of a bounded sequence must be reachable by incrementing the start. Integral endpoints require `first <= bound`. Equal endpoints form an empty range. Library assertions check the order of integral endpoints.
- Element access and iteration of the view do not allocate additional storage; the lifetime of the underlying range must cover all uses of the borrowing views.

## Example

### SIMT programming: Generate row indices for a first moment

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_views_iota {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto view = asc::std::ranges::views::iota(0, static_cast<int>(length));
    int result = 0;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += (*it + 1) * data[*it];
    }
    return result;
}
}

__global__ void process_views_iota(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_views_iota::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
