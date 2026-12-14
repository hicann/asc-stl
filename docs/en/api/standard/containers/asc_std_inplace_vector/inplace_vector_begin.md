# asc::std::inplace_vector::begin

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

`asc::std::inplace_vector::begin` returns an iterator to the first element.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Function Prototype

Member of: [`inplace_vector<T, Capacity>`](inplace_vector.md). The following is the in-class declaration; type aliases and template parameters are provided by the owning class.

### Prototype 1

```cpp
constexpr iterator begin() noexcept;
```

### Prototype 2

```cpp
constexpr const_iterator begin() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `iterator` | Borrows the position of the first element of the current container; the container must remain alive, and the past-the-end position is not dereferenceable. |
| Prototype 2 | `const_iterator` | Borrows the position of the first element of the current container; the container must remain alive, and the past-the-end position is not dereferenceable. |

## Constraints

- The returned position borrows the storage inside the object; the past-the-end iterator is not dereferenceable, and the position is invalidated once the container is destroyed.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Give the boundary candidate a bonus of one and sum the corrected scores through a const reference. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [21, 0, 6].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_begin(const int* input, int* output, unsigned count)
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
    if (!scores.empty()) {
        ++*scores.begin();
    }
    const Candidates& active = scores;
    int total = 0;
    for (auto it = active.begin(); it != active.end(); ++it) {
        total += *it;
    }
    output[row] = total;
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
