# asc::std::compare_three_way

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

Header: `<asc/std/compare>`.

`asc::std::compare_three_way` evaluates the operands’ three-way comparison. Built-in arithmetic comparisons return the native comparison category on a Host with standard comparison support. On Device, integral operands return ASC strong ordering and floating-point operands return ASC partial ordering.

This interface is provided starting from C++20+ mode.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

```cpp
namespace asc::std {
struct compare_three_way {
    template<class T, class U>
    constexpr auto operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## Parameters

Both arguments are forwarding references. `T` is deduced from the first operand, `left`, and `U` from the second, `right`. Their types may differ. The result orders `left` relative to `right`.

## Return Value

On the device, two integral operands produce `strong_ordering`. If either arithmetic operand is floating-point, the result is `partial_ordering` and a NaN gives `unordered`. For other types, the result is determined by their `operator<=>`.

## Constraints

- Arithmetic operands are compared by value on the device. A user-defined type must provide an operator<=> callable in the current execution space. Its return value is the comparison result.

## Example

### SIMT programming: Select a peak with an index tie-break

Each row contains two candidate peaks, each with a floating-point response and an unsigned input index. A thread selects the index of the larger response. On a tie it compares the integer indices with the same comparator and takes the smaller one to stabilize the selection. A NaN response produces `0xffffffffu`, reserved as an invalid index. Candidate pairs `[(3,9),(1,2)]`, `[(-0,7),(+0,3)]` and `[(NaN,1),(2,8)]` give `[9,3,0xffffffff]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

struct PeakCandidate {
    float score;
    unsigned index;
};

__global__ void select_peak_index(const PeakCandidate* peaks, unsigned* indices, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const PeakCandidate left = peaks[2 * i];
    const PeakCandidate right = peaks[2 * i + 1];
    const asc::std::compare_three_way compare{};
    const auto order = compare(left.score, right.score);
    if (order == asc::std::partial_ordering::unordered) {
        indices[i] = 0xffffffffu;
    } else if (order == 0) {
        indices[i] = compare(left.index, right.index) < 0 ? left.index : right.index;
    } else {
        indices[i] = order > 0 ? left.index : right.index;
    }
}
```

Compile this independent example in C++17. The header is available in that mode, but the comparator is first declared in C++20.

```cpp
#include <asc/std/compare>

extern "C" __global__ __vector__ void rejected_example_compare_compare_three_way(__gm__ int* out)
{
    out[0] = asc::std::compare_three_way{}(1, 2) < 0;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
