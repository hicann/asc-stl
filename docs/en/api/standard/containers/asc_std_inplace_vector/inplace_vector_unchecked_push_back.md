# asc::std::inplace_vector::unchecked_push_back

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

`asc::std::inplace_vector::unchecked_push_back` inserts an element at the end when the caller guarantees remaining capacity.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Function Prototype

Member of: [`inplace_vector<T, Capacity>`](inplace_vector.md). The following is the in-class declaration; type aliases and template parameters are provided by the owning class.

### Prototype 1

```cpp
constexpr reference unchecked_push_back(const T& value);
```

### Prototype 2

```cpp
constexpr reference unchecked_push_back(T&& value);
```

## Parameters

### Parameters of Prototype 1

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value used to copy-construct the new element at the end. |

### Parameters of Prototype 2

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value used to move-construct the new element at the end; the source may be consumed during construction. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `reference` | Borrows the newly constructed element at the end; the container and that element must remain alive. |
| Prototype 2 | `reference` | Borrows the newly constructed element at the end; the container and that element must remain alive. |

## Constraints

- size() must be less than Capacity before the call; insufficient capacity is not checked.
- Returns a reference to the new element; the element must remain alive for the duration of use of the reference.
- The corresponding construction, assignment, and destruction of elements must satisfy the non-throwing usage domain; the constexpr declaration does not guarantee constant evaluation for every T and language mode.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Round odd scores up to an even value before appending. Four inputs generate at most four candidates. Append directly and report the last score, or -1 for an empty row. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [8, -1, 2].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_unchecked_push_back(const int* input, int* output, unsigned count)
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
            if (score % 2 == 0) {
                scores.unchecked_push_back(score);
            } else {
                scores.unchecked_push_back(score + 1);
            }
        }
    }
    output[row] = scores.empty() ? -1 : scores.back();
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
