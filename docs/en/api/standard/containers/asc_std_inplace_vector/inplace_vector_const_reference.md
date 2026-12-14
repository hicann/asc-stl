# asc::std::inplace_vector::const_reference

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

`asc::std::inplace_vector::const_reference` denotes the read-only element reference type.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Declaration

Member of: [`asc::std::inplace_vector`](inplace_vector.md).

```cpp
// Excerpt of the declaration inside class asc::std::inplace_vector; template parameters and other members are provided by the owning class.
using const_reference = const T&;
```

## Constraints

- Pointers, iterators, and references borrow the element storage inside the object; they must not be used after the container is destroyed.
- After elements are erased or moved, the original positions may no longer denote the original elements; the new positions returned by the operation prevail.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Report the first valid score, or -1 for an empty row. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [8, -1, 4].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_const_reference(const int* input, int* output, unsigned count)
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
    if (scores.empty()) {
        output[row] = -1;
        return;
    }
    const Candidates& result = scores;
    Candidates::const_reference chosen = result.front();
    output[row] = chosen;
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
