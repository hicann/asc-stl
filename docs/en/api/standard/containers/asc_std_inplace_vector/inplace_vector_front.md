# asc::std::inplace_vector::front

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

`asc::std::inplace_vector::front` returns a reference to the first element; the object must be non-empty.

This interface supports both Host and the device side, both limited to the non-throwing operations listed on this page.

Standard semantics reference: [cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector).

## Function Prototype

Member of: [`inplace_vector<T, Capacity>`](inplace_vector.md). The following is the in-class declaration; type aliases and template parameters are provided by the owning class.

### Prototype 1

```cpp
constexpr reference front() noexcept;
```

### Prototype 2

```cpp
constexpr const_reference front() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `reference` | A writable reference borrowing the first element; the element must remain alive for the duration of use. |
| Prototype 2 | `const_reference` | A read-only reference borrowing the first element; the element must remain alive for the duration of use. |

## Constraints

- The container must be non-empty before the call; a removed element's lifetime ends.

## Example

Each thread handles four routing scores in one row. Negative scores are invalid. Add a bonus of one and report the first valid score, or -1 for an empty row. Rows [8,-1,5,7], [-1,-1,-1,-1], [4,0,1,-1] produce [9, -1, 5].

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_front(const int* input, int* output, unsigned count)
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
    ++scores.front();
    output[row] = result.front();
}
```

## Related APIs

- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
