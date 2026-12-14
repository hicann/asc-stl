# asc::std::ranges::crend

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

`asc::std::ranges::crend` obtains the end iterator for read-only reverse traversal from an lvalue range; the iterator does not own the underlying range.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

This name is a public constant function object; the object's implementation type does not constitute an interface commitment. The following is the call form; omitted optional parameters are governed by the constraints of each prototype.

```cpp
namespace asc::std::ranges {
crend(range);
} // namespace asc::std::ranges
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `range` | Input | The input range to be accessed or transformed; borrowed results are bound by its lifetime. |

## Return Value

Returns the end iterator of the input range; the validity of the resulting iterator is bound by the input range.

| Call form | Return type |
| --- | --- |
| Lvalue range | `decltype(ranges::rend(static_cast<const T&>(range)))` |

## Constraints

- Supports arrays and user-defined ranges; does not support initializer_list expressions formed only of braces.
- The current implementation accepts only lvalue ranges.
- The caller must keep the underlying range valid while the result is in use.

## Example

### SIMT programming: Read boundaries or statistics of a valid row

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields 2.

```cpp
#include <asc/std/ranges>

namespace row_crend {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    auto it = asc::std::ranges::rbegin(view);
    const auto stop = asc::std::ranges::crend(view);
    int sum = 0;
    for (int weight = 1; it != stop; ++it, ++weight) {
        sum += weight * *it;
    }
    return sum;
}
}

__global__ void process_crend(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_crend::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
