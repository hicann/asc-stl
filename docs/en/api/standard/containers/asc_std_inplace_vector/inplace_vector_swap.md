# asc::std::inplace_vector::swap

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

`asc::std::inplace_vector::swap` exchanges the state or elements held by two objects.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Function Prototype

Member of: [`inplace_vector<T, Capacity>`](inplace_vector.md). The following is the in-class declaration; type aliases and template parameters are provided by the owning class.

### Prototype 1

```cpp
constexpr void swap(inplace_vector& other);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | Another container with the same capacity; after the swap both hold the other's original sequence. |

## Return Value

No return value.

## Constraints

- The containers must have the same capacity. Matching elements are exchanged with `swap`, which supports overloads found by argument-dependent lookup (ADL). Extra elements are move-constructed at the end of the shorter sequence and destroyed in the original sequence.
- Element swap, move construction and destruction must not throw. The `constexpr` declaration does not guarantee constant evaluation for every `T` and language mode.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Swap the candidates into the dispatch list and retrieve its first score. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [8, -1, 4].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_swap(const int* input, int* output, unsigned count)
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
    Candidates dispatch;
    scores.swap(dispatch);
    output[row] = dispatch.empty() ? -1 : dispatch.front();
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
