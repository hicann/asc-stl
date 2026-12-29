# asc::std::erase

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

Removes all elements that compare equal to `value` by `element == value`, preserving the order of the remaining elements.

## Function Prototype

Simplified declaration in `asc::std`, omitting conditional exception specifications.

```cpp
template<class T, size_t Capacity, class U = T>
constexpr size_t erase(inplace_vector<T, Capacity>& values, const U& value);
```

## Parameters

- `values` is the fixed-capacity container to modify in place.
- `value` is the comparison value. Its type may differ from the element type if the comparison is valid.

## Return Value

Returns the number of elements removed, or 0 if none matched. The capacity stays unchanged.

## Constraints

- Available from C++17. Moving retained elements requires move assignment.
- The function reads `value` by reference. If it aliases an element, move assignment can change the value used by later comparisons. Save a separate copy first if comparisons must use a fixed value.
- Erasure invalidates the destroyed tail elements and the former end position. Retained slots can hold different values.
- All operations must be non-throwing on Device. On Host with exceptions enabled, exceptions from comparison, predicate invocation, conversion to bool or move assignment propagate to the caller. Completed moves are not rolled back.

## Example

### SIMT

Each thread processes four routing scores in one row and skips negative scores. Remove zero scores and report the number removed. Rows `[8,-1,5,7]`, `[-1,-1,-1,-1]` and `[4,0,1,-1]` produce 0, 0 and 1.

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_free_erase(const int* input, int* output, unsigned count)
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
    output[row] = static_cast<int>(asc::std::erase(scores, 0));
}
```

## Related APIs

- [`erase`](inplace_vector_erase.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [API list for this header](asc_std_inplace_vector.md)
