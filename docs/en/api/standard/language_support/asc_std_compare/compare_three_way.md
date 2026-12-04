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

For a single-core launch, `out` must hold at least 6 `int` values. Requires C++20. Integer comparisons produce strong ordering. On the device floating-point comparisons produce partial ordering. Positive and negative zero are equivalent. NaN and 1 are unordered, so none of the three relations is true. The custom rank type supplies <=> returning weak_ordering, and the comparator preserves that result. Expected output: `[1, 1, 1, 1, 0, 1]`.

```cpp
#include <asc/std/compare>

namespace s = asc::std;

struct rank {
    int key;
    friend CANN_ASC_STL_API s::weak_ordering operator<=>(rank a, rank b)
    {
        using W = s::weak_ordering;
        return a.key < b.key ? W::less : a.key > b.key ? W::greater : W::equivalent;
    }
};

extern "C" __global__ __vector__ void example_compare_compare_three_way(__gm__ int* out)
{
    const s::compare_three_way cmp{};
    out[0] = cmp(-2, 0) < 0;
    out[1] = cmp(3, 3) == 0;
    out[2] = 0 < cmp(7, 1);
    out[3] = cmp(-0.0F, 0.0F) == 0;
    const auto unordered = cmp(__builtin_nanf(""), 1.0F);
    out[4] = (unordered < 0) || (unordered == 0) || (0 < unordered);
    out[5] = cmp(rank{5}, rank{1}) == s::weak_ordering::greater;
}
```

Compile this separate rejection example as C++17. That language mode does not declare compare_three_way.

```cpp
#include <asc/std/compare>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_compare_compare_three_way(__gm__ int* out)
{
    out[0] = s::compare_three_way{}(1, 2) < 0;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
