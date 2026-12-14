# asc::std::ranges::for_each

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

`asc::std::ranges::for_each` is a callable algorithm object available since C++17; it accepts an iterator and a sentinel, or an input range, and invokes the function on each projected element. It returns `for_each_result`, which contains the end position and the function object after the calls; for non-borrowed temporary ranges the end position is `dangling`.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Declaration

This name is a public constant function object; the object's implementation type is not part of the interface commitment. The following are the call forms; omitted optional parameters are governed by the constraints of each prototype.

```cpp
namespace asc::std::ranges {
for_each(first, last, function, projection);
}  // namespace asc::std::ranges
```

```cpp
namespace asc::std::ranges {
for_each(range, function, projection);
}  // namespace asc::std::ranges
```

## Parameters

### Parameters of Call Form 1

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator to the start of the input range. |
| `last` | Input | Sentinel for the end of the input range. |
| `function` | Input | Callable object that performs an operation on each input element. |
| `projection` | Input | Projection function applied to elements before comparison or evaluation; when omitted, `asc::std::identity` is used. |

### Parameters of Call Form 2

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `range` | Input | Input range to be traversed or transformed; borrowed results are constrained by its lifetime. |
| `function` | Input | Callable object that performs an operation on each input element. |
| `projection` | Input | Projection function applied to elements before comparison or evaluation; when omitted, `asc::std::identity` is used. |

## Return Value

Returns the end position and the function object after the calls; the range overload follows the borrowing and `dangling` rules.

| Call form | Return type |
| --- | --- |
| Iterator and sentinel | `for_each_result<Iterator, Function>` |
| Range | `for_each_result<borrowed_iterator_t<Range>, Function>` |

## Constraints

- The function object must be able to accept projected elements.
- The input range must remain valid during the call.

## Example

### SIMT · Adjust every quantized channel

Increment each value and publish the full row. Use one thread per row in a one-dimensional grid. Input rows `[4, 0, 2, 4], [1, 3, 2, 1]` produce `[5, 1, 3, 5], [2, 4, 3, 2]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void range_for_each(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4] = {row[0], row[1], row[2], row[3]};
    asc::std::ranges::for_each(values, [](int& x) { ++x; });
    asc::std::copy_n(values, 4, output + 4 * i);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
