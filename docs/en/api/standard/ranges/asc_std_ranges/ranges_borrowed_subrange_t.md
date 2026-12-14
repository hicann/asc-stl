# asc::std::ranges::borrowed_subrange_t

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

`asc::std::ranges::borrowed_subrange_t` computes the result type according to the range or iterator property indicated by the name.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

The following is a declaration summary expressing the type result with public CPOs and type traits; R must satisfy range, and range_size_t additionally requires sized_range.

```cpp
namespace asc::std::ranges {
template<class R>
using borrowed_subrange_t = enable_if_t<range<R>,
    conditional_t<borrowed_range<R>, subrange<iterator_t<R>>, dangling>>;
}
```

## Constraints

- `R` must satisfy `range`; `range_size_t` is valid only for ranges whose size is queryable.
- The borrowed result type depends on `borrowed_range<R>` and does not extend the lifetime of element storage; non-borrowed temporary range results use `dangling`.

## Example

### SIMT programming: Read samples using the range’s associated types

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_borrowed_subrange_t {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    asc::std::ranges::borrowed_subrange_t<Row> selected = view;
    int result = 0;
    int weight = 1;
    auto it = selected.begin();
    const auto stop = selected.end();
    for (; it != stop; ++it) {
        result += weight++ * *it;
    }
    return result;
}
}

__global__ void process_borrowed_subrange_t(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_borrowed_subrange_t::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
