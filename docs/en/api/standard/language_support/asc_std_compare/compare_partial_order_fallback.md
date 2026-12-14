# asc::std::compare_partial_order_fallback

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

`asc::std::compare_partial_order_fallback` is a comparison function object type. Its call operator prefers an available three-way comparison, and otherwise synthesizes an `asc::std::partial_ordering` from `==` and `<`.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

Call a default-constructed function object, for example `compare_partial_order_fallback{}(left, right)`.

```cpp
namespace asc::std {
struct compare_partial_order_fallback {
    template <class T, class U>
    [[nodiscard]] constexpr partial_ordering operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## Parameters

Both arguments are forwarding references. `T` is deduced from the first operand, `left`, and `U` from the second, `right`. Their types may differ. The result orders `left` relative to `right`.

## Return Value

Returns `partial_ordering`. Compare the result against the named values `less`, `equivalent`, `greater`, `unordered`.

## Constraints

In C++17, the comparator uses the element operators. In C++20 it first tries the three-way expression on the two argument types. If that expression is available, its result is converted to the requested comparison category. For the ordinary comparison path, left < right means less, right < left means greater, and left == right means equivalent. If all three are false, the result is unordered.

## Example

### SIMT programming: Select a candidate and mark unordered inputs

Each thread chooses between two scores, selecting the right candidate only when strictly larger. A tie keeps the left candidate. With NaN the fallback returns unordered and the output is 2. Values 0 and 1 select left and right. Pairs `[(0.2,0.8), (0.9,0.1), (1,1), (1,NaN)]` give `[1,0,0,2]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void prefer_valid_score(const float* scores, unsigned char* selected, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto compare = asc::std::compare_partial_order_fallback{};
    const auto order = compare(scores[2 * i], scores[2 * i + 1]);
    if (order == asc::std::partial_ordering::unordered) {
        selected[i] = 2;
    } else {
        selected[i] = order < 0 ? 1 : 0;
    }
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
