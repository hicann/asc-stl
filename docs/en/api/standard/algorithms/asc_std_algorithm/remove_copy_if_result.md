# asc::std::ranges::remove_copy_if_result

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

This name aliases the corresponding result class.

```cpp
namespace asc::std::ranges {
template <class Iterator, class Output>
using remove_copy_if_result = in_out_result<Iterator, Output>;
}  // namespace asc::std::ranges
```

## Parameters

| Field | Meaning |
| --- | --- |
| `in` | Input position. |
| `out` | Output position. |

## Constraints

When each field is convertible, the result can be converted by copying an lvalue or moving an rvalue. Stored pointers and iterators extend no lifetime; input positions from non-borrowed temporary ranges are dangling.

## Example

### SIMT · Publish the written prefix and its length

Use the returned output position to publish the valid prefix. The first four slots hold data padded with -1, and the last stores the written count. Use one thread per row in a one-dimensional grid. Input rows `[4, 0, 2, 4], [1, 3, 2, 1]` produce `[4, 2, 4, -1, 3], [1, 3, 2, 1, 4]`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void consume_remove_copy_if_result(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4] = {row[0], row[1], row[2], row[3]};
    int* dest = output + 5 * i;
    const asc::std::ranges::remove_copy_if_result<int*, int*> result =
        asc::std::ranges::remove_copy_if(values, dest, [](int x) { return x == 0; });
    asc::std::fill(result.out, dest + 4, -1);
    dest[4] = static_cast<int>(result.out - dest);
}
```

## Related APIs

- [<asc/std/algorithm>](asc_std_algorithm.md)
