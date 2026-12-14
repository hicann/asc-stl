# asc::std::ranges::view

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

`asc::std::ranges::view` checks the following range conditions: satisfies `range<T>` and `movable<T>`, and `enable_view<T>` is true; view identity itself does not guarantee ownership of the underlying elements.

In C++17, an `inline constexpr bool` variable template of the same name is provided; in C++20 and above with concepts enabled, a native concept is provided. Both forms can be used in `static_assert`, and in C++17 it can also be used with `enable_if`. Constrained template parameters, `requires`, and constraint subsumption still require C++20 language support.

Standard semantics reference: [cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges).

## Declaration

In C++17, this public name is an inline constexpr bool variable template; in C++20 with concepts enabled, it is a native concept. The following queries its boolean value under the same public name and does not redeclare the interface; satisfies_view is only an example query name.

```cpp
template<class T>
inline constexpr bool satisfies_view = asc::std::ranges::view<T>;
```

## Constraints

- Satisfies `range<T>` and `movable<T>`, and `enable_view<T>` is true; view identity itself does not guarantee ownership of the underlying elements.
- The same-named boolean template in C++17 can be used in static_assert or SFINAE; native concept syntax and constraint subsumption require the corresponding C++20 language capabilities.
- The compile-time condition being satisfied still requires users to comply with iterator validity, complexity, and the corresponding semantic requirements.

## Example

### SIMT programming: Select a row operation supported by its range

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    static_assert(asc::std::ranges::view<Row>);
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

__global__ void process_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_view::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
