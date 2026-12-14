# asc::std::inplace_vector::`operator=`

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

Header: `<asc/std/inplace_vector>`.

`asc::std::inplace_vector::operator=` updates the object according to the selected assignment overload and returns the specified result.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Function Prototype

Member of: [`inplace_vector<T, Capacity>`](inplace_vector.md). The following is the in-class declaration; type aliases and template parameters are provided by the owning class.

### Prototype 1

```cpp
constexpr inplace_vector& operator=(const inplace_vector& other);
```

### Prototype 2

```cpp
constexpr inplace_vector& operator=(inplace_vector&& other);
```

## Parameters

### Parameters of Prototype 1

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The copy assignment source; assignment proceeds over the common prefix, and the size difference is constructed or destroyed. |

### Parameters of Prototype 2

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The move assignment source; the source size is unchanged, and the elements may be moved. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `inplace_vector&` | Returns a reference to *this; the receiving object must cover the period of use of this reference. |
| Prototype 2 | `inplace_vector&` | Returns a reference to *this; the receiving object must cover the period of use of this reference. |

## Constraints

- The corresponding element copy/move construction and assignment must be valid; after the move the source keeps its element count, and the element state is determined by T.
- The corresponding construction, assignment, and destruction of elements must satisfy the non-throwing usage domain; the constexpr declaration does not guarantee constant evaluation for every T and language mode.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Copy-assign the snapshot and move-assign it into the dispatch list, then report the count. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [3, 0, 3].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_operator_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    Candidates snapshot;
    snapshot = scores;
    Candidates dispatch;
    dispatch = static_cast<Candidates&&>(snapshot);
    output[row] = static_cast<int>(dispatch.size());
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
