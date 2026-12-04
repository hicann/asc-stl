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

The final check constructs an equivalent result from a zero signed char. For a single-core launch, `out` must hold at least 12 `int` values. Comparisons against the literal 0 test the direction of the comparison. Reversing the operands reverses the relation. The signed-char constructor and value() supplied by this implementation demonstrate the −1 code for less. The unordered constant equals itself as a category value. Compared with zero it is unequal and has no ordering direction. Expected output: `[1, 1, 1, 1, 1, 1, 1, 0, -1, 1, 1, 0, 1]`.

```cpp
#include <asc/std/compare>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_compare_partial_ordering(__gm__ int* out)
{
    using O = s::partial_ordering;
    const O less = O::less, middle = O::equivalent, greater = O::greater;
    out[0] = less < 0 && 0 > less;
    out[1] = less <= 0 && 0 >= less;
    out[2] = greater > 0 && 0 < greater;
    out[3] = greater >= 0 && 0 <= greater;
    out[4] = middle == 0 && 0 == middle;
    out[5] = less != 0 && 0 != greater;
    out[6] = O::equivalent == middle && less != greater;
    out[7] = greater < 0;
    const O explicit_less{static_cast<signed char>(-1)};
    out[8] = explicit_less.value();
    const O u = O::unordered;
    out[9] = u == u;
    out[10] = u != 0;
    out[11] = u < 0 || u <= 0 || u > 0 || u >= 0 ||
              0 < u || 0 <= u || 0 > u || 0 >= u;
    out[12] = O{static_cast<signed char>(0)}.value() == 0;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
