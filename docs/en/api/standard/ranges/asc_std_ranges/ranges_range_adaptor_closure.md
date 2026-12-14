# asc::std::ranges::range_adaptor_closure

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

`asc::std::ranges::range_adaptor_closure<Derived>` is the CRTP base class for custom range adaptor closures, enabling callable objects to participate in range pipelines and closure composition. It does not denote a dangling result.

## Declaration

The public CRTP base class has a single template parameter Derived; it is used to declare custom callable objects as range adaptor closures.

```cpp
namespace asc::std::ranges {
template<class Derived>
class range_adaptor_closure;
}
```

## Constraints

- Derived must be a class type without cv-qualifiers and must publicly derive from this base class with its own type; this base class is usable in both C++17 and C++20.
- The pipeline of a range with a closure and the composition between closures participate in overload resolution only when the corresponding closure call expression is valid.

## Example

### SIMT programming: Compose a valid sampling window

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -8.

```cpp
#include <asc/std/ranges>
#include <asc/std/utility>

namespace row_range_adaptor_closure {
struct FirstTwo : asc::std::ranges::range_adaptor_closure<FirstTwo> {
    template<class R>
    CANN_ASC_STL_API auto operator()(R&& range) const
    {
        return asc::std::ranges::views::take(asc::std::forward<R>(range), 2);
    }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    auto row = asc::std::ranges::subrange<int*>(data, data + length);
    auto view = row | asc::std::ranges::views::drop(1) | FirstTwo{};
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

__global__ void process_range_adaptor_closure(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_range_adaptor_closure::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
