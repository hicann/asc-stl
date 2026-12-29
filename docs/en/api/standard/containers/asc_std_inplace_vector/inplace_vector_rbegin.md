# asc::std::inplace_vector::rbegin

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

Include `<asc/std/inplace_vector>`.

Returns the start of reverse traversal. Dereferencing this iterator accesses the last element of a nonempty container.

## Function Prototype

Member of [`asc::std::inplace_vector`](inplace_vector.md).

```cpp
constexpr reverse_iterator rbegin() noexcept;
constexpr const_reverse_iterator rbegin() const noexcept;
```

## Parameters

None.

## Return Value

Returns a reverse iterator based on `end()`. The non-const overload returns a writable iterator. The const overload returns a read-only iterator.

## Constraints

- Available on Host and Device from C++17. In an empty container the reverse start and end are equal.
- Do not dereference the reverse end. Iterators borrow the container storage. Obtain a new iterator if its base position is invalidated.

## Example

### SIMT

Each thread processes four routing scores in one row and skips negative scores. Search backward for the first positive score, returning 0 if none is found. Rows `[8,-1,5,7]`, `[-1,-1,-1,-1]` and `[4,0,1,-1]` produce 7, 0 and 1.

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_rbegin(const int* input, int* output, unsigned count)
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
    auto it = scores.rbegin();
    int selected = 0;
    for (; it != scores.rend(); ++it) {
        if (*it > 0) {
            selected = *it;
            break;
        }
    }
    output[row] = selected;
}
```

## Related APIs

- [`rend`](inplace_vector_rend.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
