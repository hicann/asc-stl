# asc::std::ranges::zip_view::size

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

`asc::std::ranges::zip_view::size` returns the number of elements contained in the current object.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Function Prototype

Member of: [`asc::std::ranges::zip_view`](ranges_zip_view.md). The following are in-class declarations, where `first_` and `second_` denote the two underlying views.

```cpp
constexpr asc::std::size_t size()
    noexcept(noexcept(asc::std::ranges::size(asc::std::declval<FirstView&>())) &&
        noexcept(asc::std::ranges::size(asc::std::declval<SecondView&>())));
```

```cpp
constexpr asc::std::size_t size() const
    noexcept(noexcept(asc::std::ranges::size(asc::std::declval<const FirstView&>())) &&
        noexcept(asc::std::ranges::size(asc::std::declval<const SecondView&>())));
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `asc::std::size_t` | The smaller of the sizes of the two underlying views, i.e. the number of element pairs that can be formed. |

## Constraints

- Both underlying views must support `asc::std::ranges::size`; the `const` overload additionally requires the size expressions on constant underlying views to be valid.
- The current `zip_view` combines two views that support random access and size queries; the underlying element storage it borrows must remain valid.
- This member does not traverse elements; when both underlying size queries do not throw, this member does not throw either.

## Example

### SIMT programming: Accumulate filter taps up to the shorter input

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Pair up to three taps with weights 1, −1 and 2 and return their dot product. Input [2,0,−4,3] with valid length three yields -6.

```cpp
#include <asc/std/ranges>
#include <asc/std/tuple>

namespace row_zip_view_size {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row samples(data, data + length);
    int weights[] = {1, -1, 2};
    Row taps(weights, weights + 3);
    asc::std::ranges::zip_view<Row, Row> view(samples, taps);
    const auto count = view.size();
    int sum = 0;
    auto it = view.begin();
    for (decltype(view.size()) j = 0; j < count; ++j, ++it) {
        auto pair = *it;
        sum += asc::std::get<0>(pair) * asc::std::get<1>(pair);
    }
    return sum;
}
}

__global__ void process_zip_view_size(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_zip_view_size::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [`asc::std::ranges::zip_view`](ranges_zip_view.md)
- [API list for this header](asc_std_ranges.md)
