# asc::std::ranges::repeat_view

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

`repeat_view<T, Bound>` stores one value of T; each dereference of the iterator returns a const T& to that value, and the number of repetitions is determined by Bound. The default Bound is ptrdiff_t, and the default number of repetitions is 0.

## Declaration

The declaration summary keeps the public default arguments; the types and member operations must still satisfy the conditions below.

```cpp
namespace asc::std::ranges {
template<class T, class Bound = ptrdiff_t>
class repeat_view;
}
```

## Constraints

- T must be a cv-unqualified object type and movable-constructible; Bound must satisfy semiregular and be an integer type with a usable difference type, or unreachable_sentinel_t.
- The bounded repetition count must be non-negative; explicit value construction must provide the bound argument.
- views::repeat provides only the two-argument form taking the value and the bound; the single-argument unbounded factory is not provided.
- Each dereference borrows the same value stored inside the view; the view must cover the lifetime of the references and iterator uses.

## Example

### SIMT programming: Broadcast a gain across a valid row width

Each thread reads one record with four initialized physical slots. Clamp the unsigned valid length to four. Iterators and borrowed views are consumed while row storage is alive. Compute a weighted sum in traversal order using weights starting at one. Input [2,0,−4,3] with valid length three yields 12.

```cpp
#include <asc/std/ranges>

namespace row_repeat_view {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    asc::std::ranges::repeat_view<int, int> view(data[0], static_cast<int>(length));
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

__global__ void process_repeat_view(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_repeat_view::reduce(data, requested < 4 ? requested : 4);
}
```

## Related APIs

- [API list for this header](asc_std_ranges.md)
