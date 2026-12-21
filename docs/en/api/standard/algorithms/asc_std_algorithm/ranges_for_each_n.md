# asc::std::ranges::for_each_n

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

Header: `<asc/std/algorithm>`.

`asc::std::ranges::for_each_n` invokes the function on a specified number of elements one by one, available since C++17, with support for projections; it returns the end iterator and the function object after the calls.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Declaration

This name is a public constant function object; the object's implementation type is not part of the interface commitment. The following are the call forms; omitted optional parameters are governed by the constraints of each prototype.

```cpp
namespace asc::std::ranges {
for_each_n(first, count, function, projection);
}  // namespace asc::std::ranges
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator to the start of the input range. |
| `count` | Input | Number of elements to process; when zero, the function is not invoked and the start iterator is retained. |
| `function` | Input | Callable object that performs an operation on each input element. |
| `projection` | Input | Projection function applied to elements before comparison or evaluation; when omitted, `asc::std::identity` is used. |

## Return Value

Returns a result object containing the iterator after processing the specified number of elements and the function object after the calls.

| Call form | Return type |
| --- | --- |
| Iterator and count | `for_each_n_result<Iterator, Function>` |

## Constraints

- `count` must be nonnegative. At least `count` valid elements must be available starting at `first`. Zero accesses no elements. Library assertions diagnose negative counts.
- The function object must be able to accept projected elements.

## Example

### SIMT · Adjust two control channels

Increment only the first two channels and retain the rest. Use one thread per row in a one-dimensional grid. Input rows `[4, 0, 2, 4], [1, 3, 2, 1]` produce `[5, 1, 2, 4], [2, 4, 2, 1]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void range_for_each_n(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4] = {row[0], row[1], row[2], row[3]};
    asc::std::ranges::for_each_n(values, 2, [](int& x) { ++x; });
    asc::std::copy_n(values, 4, output + 4 * i);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
