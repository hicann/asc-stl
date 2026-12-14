# asc::std::ranges::views::single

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

`asc::std::ranges::views::single` creates a view containing a single value.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

This name is a public constant function object; the implementation type of the object does not constitute an interface commitment. The following is the call form; omitted optional arguments follow the constraints of the prototypes.

```cpp
// Excerpt of the declaration inside asc::std::ranges::views; template parameters and other members are provided by the enclosing class.
single(value);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value used to construct the view or fill the range. |

## Return Value

Returns a view containing only the given value.

| Call form | Return type |
| --- | --- |
| Single value | `single_view<decay_t<T>>` |

## Constraints

- Element access and iteration of the view do not allocate additional storage; the lifetime of the underlying range must cover all uses of the borrowing views.

## Example

### SIMT programming: Expose a one-channel bias as a range

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. The fixed-width owning or bias view reads initialized physical slots. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>

namespace row_views_single {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto view = asc::std::ranges::views::single(data[0]);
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

__global__ void process_views_single(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_views_single::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
