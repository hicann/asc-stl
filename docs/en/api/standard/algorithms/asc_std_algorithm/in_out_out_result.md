# asc::std::ranges::in_out_out_result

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

Include `<asc/std/algorithm>`. Stores input and output positions returned by range algorithms without owning the underlying storage.

## Declaration

The class declaration excerpt shows result fields only; field attributes and conversion operators are omitted.

```cpp
namespace asc::std::ranges {
template <class Input, class Output1, class Output2>
struct in_out_out_result {
    Input in;
    Output1 out1;
    Output2 out2;
};
}  // namespace asc::std::ranges
```

## Parameters

| Field | Meaning |
| --- | --- |
| `in` | Input position. |
| `out1` | Output position. |
| `out2` | Output position. |

## Constraints

When each field is convertible, the result can be converted by copying an lvalue or moving an rvalue. Stored pointers and iterators extend no lifetime; input positions from non-borrowed temporary ranges are dangling.

## Example

### SIMT · Compute two work counts from a partition result

Store positive workloads and waiting entries in two independent four-word GM segments. Fill unused slots with -1 and record the two counts from the returned output positions. Use one thread per row in a one-dimensional grid. Input rows `[4, 0, 2, 4], [1, 3, 2, 1]` produce `[4, 2, 4, -1, 0, -1, -1, -1, 3, 1], [1, 3, 2, 1, -1, -1, -1, -1, 4, 0]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void consume_in_out_out_result(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int* yes = output + 10 * i;
    int* no = yes + 4;
    asc::std::fill_n(yes, 8, -1);
    const asc::std::ranges::in_out_out_result<const int*, int*, int*> ends =
        asc::std::ranges::partition_copy(row, row + 4, yes, no, [](int x) { return x > 0; });
    yes[8] = static_cast<int>(ends.out1 - yes);
    yes[9] = static_cast<int>(ends.out2 - no);
}
```

## Related APIs

- [<asc/std/algorithm>](asc_std_algorithm.md)
