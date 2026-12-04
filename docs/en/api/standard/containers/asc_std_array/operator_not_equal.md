# `asc::std::operator!=` (array)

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

Header: `<asc/std/array>`.

At least one pair of corresponding elements compares unequal.

## Function Prototype

Declared in namespace `asc::std`.

```cpp
template<class T, size_t Size>
constexpr bool operator!=(const array<T, Size>& left, const array<T, Size>& right);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Left operand of the comparison; the comparison does not modify it. |
| `right` | Input | Right operand of the comparison; the comparison does not modify it. |

`T` is the element type, and `Size` is the number of elements, identical for both sides.

## Return Value

Returns a `bool`. For two empty arrays the result is false.

## Constraints

The comparison uses element `==`. No elements are read from a zero-length array.

## Example

The kernel writes 4 integers to `out` in global memory. Both operands have the same element type and length. The first elements tie. At index 1, −1 precedes 0, so the last elements 9 and −8 do not affect the ordering. The four != comparisons use the original order, reversed order, an equal copy and two empty arrays. The empty arrays compare equal. Expected output: `[1, 1, 0, 0]`.

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_operator_not_equal(__gm__ int* out)
{
    const s::array<int, 3> left{{2, -1, 9}}, right{{2, 0, -8}}, copy = left;
    const s::array<int, 0> empty_a{}, empty_b{};
    out[0] = left != right;
    out[1] = right != left;
    out[2] = left != copy;
    out[3] = empty_a != empty_b;
}
```

## Related Comparison Interfaces

See also the comparison operators for [variant](../../utilities/asc_std_variant/operator_not_equal.md), [string_view](../../strings/asc_std_string_view/operator_not_equal.md), [optional](../../utilities/asc_std_optional/operator_not_equal.md), [scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_not_equal.md), [complex](../../numerics/asc_std_complex/operator_not_equal.md), [philox_engine](../../numerics/asc_std_random/philox_engine_operator_not_equal.md), [uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_not_equal.md), [uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_not_equal.md).
