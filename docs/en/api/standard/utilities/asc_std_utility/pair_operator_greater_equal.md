# `asc::std::operator>=` (pair)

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

Header: `<asc/std/utility>`.

Checks whether `left` is lexicographically greater than or equivalent to `right`. The second members are compared only if the first members compare equivalent.

## Function Prototype

The following are function template declarations in the `asc::std` namespace; execution-space macros are omitted.

```cpp
template<class T1, class T2>
constexpr bool operator>=(const pair<T1, T2>& left, const pair<T1, T2>& right);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left operand of the comparison; the comparison does not modify it. |
| `right` | Input | The right operand of the comparison; the comparison does not modify it. |

`T1` and `T2` are the first and second element types of the pair.

## Return Value

Returns `bool`: `true` when the comparison relation holds, `false` otherwise.

## Constraints

- In C++17, the members must support `<` and define a strict weak ordering. The result is equivalent to `!(left < right)`.
- In C++20 with three-way comparison and concepts enabled, the result of `<` for each member must be usable as a Boolean condition. The comparison uses `(left <=> right) >= 0`. An unordered comparison returns `false`. If the first members are unordered, comparison stops before the second members.

## Example

### SIMT · Check whether the left coordinate follows or equals the right

Each thread reads two row-column coordinates from four consecutive integers. The first two integers form the left coordinate. Input `[[1,8,2,0],[2,1,2,1],[3,4,3,2]]` produces `[0, 1, 1]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_pair_operator_greater_equal(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto lhs = asc::std::make_pair(row[0], row[1]);
    const auto rhs = asc::std::make_pair(row[2], row[3]);
    output[i] = lhs >= rhs;
}
```

## Related APIs

- [`asc::std::operator<=>` (pair, C++20)](pair_operator_three_way.md)
- [API list for this header](asc_std_utility.md)
