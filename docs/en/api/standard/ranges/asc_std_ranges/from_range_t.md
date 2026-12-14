# asc::std::from_range_t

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

`asc::std::from_range_t` is an empty tag type identifying the "construct from range" overload; the corresponding constant is `asc::std::from_range`. It does not denote a dangling result, and it does not store or take ownership of a range.

## Declaration

```cpp
namespace asc::std {
struct from_range_t;
} // namespace asc::std
```

## Constraints

- Serves only as a tag for constructor or function overloads; whether a specific type has a constructor accepting this tag must be checked in that type's interface.
- The construction tag does not start traversal, does not store element addresses, and does not extend the range's lifetime.

## Example

### SIMT programming: Construct a first moment from a valid input range

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields -10.

```cpp
#include <asc/std/ranges>

namespace row_from_range_t {
struct RowMoment {
    int result = 0;
    template<class R>
    CANN_ASC_STL_API RowMoment(asc::std::from_range_t, R&& row)
    {
        int weight = 1;
        for (int value : row) {
            result += weight++ * value;
        }
    }
};

CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::subrange<int*> view(data, data + length);
    return RowMoment(asc::std::from_range_t{}, view).result;
}
}

__global__ void process_from_range_t(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_from_range_t::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
