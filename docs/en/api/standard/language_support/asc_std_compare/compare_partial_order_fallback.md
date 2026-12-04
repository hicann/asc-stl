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

For a single-core launch, `out` must hold at least 5 `int` values. First construct the comparator and pass it two values. The ticket type supplies only == and <, both of which inspect key and ignore label, so two tickets with key 2 compare equivalent. In C++20, ranked supplies <=> returning partial_ordering. C++17 uses ordinary comparisons. NaN compared with 1 yields unordered. Expected output: `[1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/compare>

namespace s = asc::std;

struct ticket {
    int key;
    int label;
    friend CANN_ASC_STL_API bool operator==(ticket a, ticket b) { return a.key == b.key; }
    friend CANN_ASC_STL_API bool operator<(ticket a, ticket b) { return a.key < b.key; }
};
#if __cplusplus >= 202002L
struct ranked {
    int key;
    friend CANN_ASC_STL_API s::partial_ordering operator<=>(ranked a, ranked b)
    {
        using O = s::partial_ordering;
        return a.key < b.key ? O::less : a.key > b.key ? O::greater : O::equivalent;
    }
};
#endif

extern "C" __global__ __vector__ void example_compare_compare_partial_order_fallback(__gm__ int* out)
{
    const s::compare_partial_order_fallback cmp{};
    ticket left{2, 7}, same{2, 8};
    out[0] = cmp(left, ticket{4, 1}) == s::partial_ordering::less;
    out[1] = cmp(left, same) == s::partial_ordering::equivalent;
    out[2] = cmp(ticket{5, 0}, left) == s::partial_ordering::greater;
#if __cplusplus >= 202002L
    out[3] = cmp(ranked{5}, ranked{2}) == s::partial_ordering::greater;
#else
    out[3] = cmp(ticket{5, 0}, left) == s::partial_ordering::greater;
#endif
    const float nan = __builtin_nanf("");
    out[4] = cmp(nan, 1.0F) == s::partial_ordering::unordered;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
