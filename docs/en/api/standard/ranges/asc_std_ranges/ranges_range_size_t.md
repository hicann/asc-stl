# asc::std::ranges::range_size_t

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

`asc::std::ranges::range_size_t` computes the result type according to the range or iterator property indicated by the name.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

The following is a declaration summary expressing the type result with public CPOs and type traits; R must satisfy range, and range_size_t additionally requires sized_range.

```cpp
namespace asc::std::ranges {
template<class R>
using range_size_t = decltype(::asc::std::ranges::size(::asc::std::declval<R&>()));
}
```

## Constraints

- This is a compile-time query of the type obtained by accessing the range as an lvalue; it does not invoke runtime traversal and does not extend the lifetime of the range or elements.
- `R` must satisfy `range`; the size type query additionally requires `ranges::size` to be valid.

## Example

### SIMT programming: Read samples using the range’s associated types

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Return the last valid sample or zero for an empty row. Input [2,0,−4,3] with valid length three yields -4.

```cpp
#include <asc/std/ranges>

namespace row_range_size_t {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    const asc::std::ranges::range_size_t<Row> width = static_cast<asc::std::ranges::range_size_t<Row>>(length);
    return width == 0 ? 0 : data[width - 1];
}
}

__global__ void process_range_size_t(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_range_size_t::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
