# `asc::std::operator<=>` (pair)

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

Since C++20, compares two pairs of the same type lexicographically. Returns the first-member comparison immediately if it yields less, greater or unordered. Only equivalent first members lead to a comparison of the second members.

## Function Prototype

Simplified declaration in namespace `asc::std`.

```cpp
template<class T1, class T2>
constexpr auto operator<=>(const pair<T1, T2>& left, const pair<T1, T2>& right);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The left operand of the comparison; the comparison does not modify it. |
| `right` | Input | The right operand of the comparison; the comparison does not modify it. |

`T1` and `T2` are the first and second element types of the pair.

## Return Value

Returns the weaker of the two member comparison categories. If either comparison has partial ordering, the result type is `partial_ordering`. Otherwise, a weak ordering gives `weak_ordering`. Two strong orderings give `strong_ordering`.

A Host with standard comparison support uses the categories in `std`. A Device or a Host without that support uses the categories in `asc::std`. When the result is unordered, all four comparisons with zero (`<`, `>`, `<=` and `>=`) return `false`.

## Constraints

- Requires C++20 with three-way comparison and concepts. For each member type, the result of `<` must be usable as a Boolean condition.
- A three-way comparable member keeps its comparison category. If a member provides only a strict weak ordering via `<`, comparing in both directions synthesizes a weak ordering without requiring `==`.
- The comparison is `noexcept` when the comparisons for both members are nonthrowing.
- On Device, member comparisons must be callable in the current execution space and must not throw.

## Example

### SIMT · Compare candidates by score and index

Launch a one-dimensional grid of at least `count` threads. Each thread compares two adjacent candidates. The input buffer holds `2 * count` candidates and the separate output buffer holds `count` integers.

Compare the scores first and use the indices only for equivalent scores. If either score is NaN, the indices have no effect. The output codes `-1`, `0`, `1` and `2` mean less, equivalent, greater and unordered, respectively. The pairs `[(2,9),(3,1)]`, `[(2,1),(2,1)]`, `[(4,8),(4,3)]` and `[(NaN,0),(1,1)]` produce `[-1,0,1,2]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

struct Candidate {
    float score;
    unsigned index;
};

__global__ void compare_candidates(const Candidate* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using key = asc::std::pair<float, unsigned>;
    const Candidate a = input[2 * i];
    const Candidate b = input[2 * i + 1];
    const auto order = key{a.score, a.index} <=> key{b.score, b.index};
    if (order < 0) {
        output[i] = -1;
    } else if (order > 0) {
        output[i] = 1;
    } else {
        output[i] = order == 0 ? 0 : 2;
    }
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
