# asc::std::ranges::zip_view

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

`zip_view<FirstView, SecondView>` traverses exactly two underlying views in lockstep, representing the current element as a tuple of two element references; the length is the shorter of the two.

## Declaration

```cpp
namespace asc::std::ranges {
template<class FirstView, class SecondView>
class zip_view;
}
```

## Constraints

- Currently only exactly two random-access and sized ranges are supported; arbitrary view packs are not supported.
- Each tuple element preserves its underlying dereference type: references permit write-back to writable elements, while value-returning transformations store values in the corresponding tuple elements. Ownership of borrowed storage is not transferred.
- Modern traversal capability and the legacy iterator category are preserved separately; a value-returning random-access transform view is a valid input. Default-constructible iterators satisfy the sentinel requirements of range algorithms, so zip can be consumed by algorithms such as `ranges::transform`.
- Const iteration requires both sides to be const-traversable, with each const iterator type identical to its non-const form.
- The actually borrowed underlying storage must cover all iteration accesses.

## Example

### SIMT programming: Accumulate filter taps up to the shorter input

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Pair up to three taps with weights 1, −1 and 2 and return their dot product. Input [2,0,−4,3] with valid length three yields -6.

```cpp
#include <asc/std/ranges>
#include <asc/std/tuple>

namespace row_zip_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row samples(data, data + length);
    int weights[] = {1, -1, 2};
    Row taps(weights, weights + 3);
    asc::std::ranges::zip_view<Row, Row> view(samples, taps);
    int result = 0;
    auto it = view.begin();
    const auto stop = view.end();
    for (; it != stop; ++it) {
        result += asc::std::get<0>(*it) * asc::std::get<1>(*it);
    }
    return result;
}
}

__global__ void process_zip_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_zip_view::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
