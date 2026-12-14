# `asc::std::operator>` (tuple)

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

Header: `<asc/std/tuple>`.

`asc::std::operator>` (tuple free comparison function template) determines whether the left operand is greater than the right operand.

Standard semantics reference: [cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple).

## Function Prototype

```cpp
template<class... Left, class... Right> constexpr bool asc::std::operator>(const tuple<Left...>& left, const tuple<Right...>& right);
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Left`, `Right` | The element type packs of the two tuples; the number of elements must be the same. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left`, `right` | Input | The two tuples being compared. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the two tuples compare greater in lexicographic order (equivalent to right operand < left operand), and `false` otherwise. |

## Constraints

- The two tuples must have the same number of elements; each pair of corresponding elements must support the comparison required by this operation.
- Equality requires all corresponding elements to be equal; ordered comparisons are lexicographic, and the result is determined by the first unequal element.

## Example

### SIMT · Compare two-dimensional sparse coordinates

The first and second pairs encode two coordinates. Compare the tuples and publish a mask. One thread handles each record. Input `[[1,8,2,0],[1,8,1,8],[2,1,1,8]]` gives `[[0],[0],[1]]`.

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_operator_greater(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto a = asc::std::make_tuple(row[0], row[1]);
    const auto b = asc::std::make_tuple(row[2], row[3]);
    output[i] = a > b;
}
```

## Related APIs

- [API list for this header](asc_std_tuple.md)
