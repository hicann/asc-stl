# asc::std::ranges::subrange::prev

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

`asc::std::ranges::subrange::prev` returns a new subrange with its start moved backward.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`subrange`](ranges_subrange.md). SFINAE selection parameters are omitted below. The const lvalue form of next requires `forward_iterator<It>`; prev requires `bidirectional_iterator<It>`; It defaults to Iter. The distance type is ptrdiff_t of the implementation platform.

### Prototype 1

```cpp
template<class It = Iter>
constexpr subrange prev(ptrdiff_t amount = 1) const;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `amount` | Input | The signed position offset, in iterator steps; 1 when omitted. Positive values move the start in the reverse direction, negative values in the forward direction. |

## Return Value

Returns a copy of the subrange with its start moved in the reverse direction by amount, without changing the original object.

## Constraints

- Moving in the positive direction stops at the original end; negative movement requires bidirectional_iterator and must not move past the reachable underlying start boundary.
- amount and the conversion to `iter_difference_t<Iter>` must be representable; prev additionally requires negation to be valid.
- The result still borrows the original storage and does not extend the lifetime of the elements.

## Example

### SIMT programming: Read a subrange bounded by the valid length

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_subrange_prev {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    const int skip = length == 0 ? 0 : 1;
    asc::std::ranges::subrange<int*> tail(data + skip, data + length);
    auto view = tail.prev(skip);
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

__global__ void process_subrange_prev(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_subrange_prev::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [`asc::std::ranges::subrange`](ranges_subrange.md)
- [API list for this header](asc_std_ranges.md)
