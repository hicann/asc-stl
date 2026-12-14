# asc::std::inplace_vector::unchecked_emplace_back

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

`asc::std::inplace_vector::unchecked_emplace_back` constructs an element in place at the end when the caller guarantees remaining capacity.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Function Prototype

Member of: [`inplace_vector<T, Capacity>`](inplace_vector.md). The following is the in-class declaration; type aliases and template parameters are provided by the owning class.

### Prototype 1

```cpp
template<class... Args>
constexpr reference unchecked_emplace_back(Args&&... args);
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Args` | The pack of argument types for constructing the new element; T must be constructible with the corresponding value categories. |

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `args` | Input | The arguments forwarded to T's constructor; they must be valid during construction, and any borrows held by T must additionally satisfy their lifetimes. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `reference` | Borrows the newly constructed element at the end; the container and that element must remain alive. |

## Constraints

- size() must be less than Capacity before the call; insufficient capacity is not checked.
- Returns a reference to the new element; the element must remain alive for the duration of use of the reference.
- The corresponding construction, assignment, and destruction of elements must satisfy the non-throwing usage domain; the constexpr declaration does not guarantee constant evaluation for every T and language mode.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Four inputs generate at most four candidates. Append directly and report the last score, or -1 for an empty row. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [7, -1, 1].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_unchecked_emplace_back(const int* input, int* output, unsigned count)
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
            scores.unchecked_emplace_back(score);
        }
    }
    output[row] = scores.empty() ? -1 : scores.back();
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
