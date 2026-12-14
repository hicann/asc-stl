# asc::std::partial_ordering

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

`asc::std::partial_ordering` represents a partial ordering result that may include the unordered state.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

```cpp
namespace asc::std {
class partial_ordering {
public:
    static const partial_ordering less, equivalent, greater, unordered;
    constexpr explicit partial_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
};

constexpr bool operator==(partial_ordering left, partial_ordering right) noexcept;
constexpr bool operator==(partial_ordering result, void*) noexcept;
constexpr bool operator==(void*, partial_ordering result) noexcept;
constexpr bool operator!=(partial_ordering left, partial_ordering right) noexcept;
constexpr bool operator!=(partial_ordering result, void*) noexcept;
constexpr bool operator!=(void*, partial_ordering result) noexcept;
constexpr bool operator<(partial_ordering result, void*) noexcept;
constexpr bool operator<(void*, partial_ordering result) noexcept;
constexpr bool operator<=(partial_ordering result, void*) noexcept;
constexpr bool operator<=(void*, partial_ordering result) noexcept;
constexpr bool operator>(partial_ordering result, void*) noexcept;
constexpr bool operator>(void*, partial_ordering result) noexcept;
constexpr bool operator>=(partial_ordering result, void*) noexcept;
constexpr bool operator>=(void*, partial_ordering result) noexcept;
} // namespace asc::std
```

## Constraints

The unordered state describes operands for which no direction or equivalence is established, for example a NaN and a finite float. The named objects encode less as −1, equivalent as 0 and greater as 1. unordered has code 2. The explicit constructor accepts a signed char and value() returns that byte unchanged. Use the named constants for comparison outcomes.

Equality between two instances of this category compares their stored codes. For comparisons against zero, use the integer literal 0 or nullptr. The zero-side parameter has type void*. A negative result means the left input preceded the right input in the original comparison.

## Example

### SIMT programming: Distinguish rises, ties, falls and unordered scores

A thread compares a score with its reference. The output is −1 for a smaller score, 0 for equivalent and 1 for greater. It uses 2 for unordered inputs such as NaN. Pairs `[(1,2), (-0,+0), (3,2), (NaN,2)]` give `[-1,0,1,2]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void label_score_relation(const float* scores, int* labels, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::partial_ordering order =
        asc::std::compare_partial_order_fallback{}(scores[2 * i], scores[2 * i + 1]);
    if (order == asc::std::partial_ordering::unordered) {
        labels[i] = 2;
    } else {
        labels[i] = order < 0 ? -1 : order > 0 ? 1 : 0;
    }
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
