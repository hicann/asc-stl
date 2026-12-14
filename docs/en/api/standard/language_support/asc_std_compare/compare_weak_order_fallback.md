# asc::std::compare_weak_order_fallback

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

`asc::std::compare_weak_order_fallback` is a comparison function object type. Its call operator prefers an available three-way comparison, and otherwise synthesizes an `asc::std::weak_ordering` from `==` and `<`.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

Call a default-constructed function object, for example `compare_weak_order_fallback{}(left, right)`.

```cpp
namespace asc::std {
struct compare_weak_order_fallback {
    template <class T, class U>
    [[nodiscard]] constexpr weak_ordering operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## Parameters

Both arguments are forwarding references. `T` is deduced from the first operand, `left`, and `U` from the second, `right`. Their types may differ. The result orders `left` relative to `right`.

## Return Value

Returns `weak_ordering`. Compare the result against the named values `less`, `equivalent`, `greater`.

## Constraints

In C++17, the comparator uses the element operators. In C++20 it first tries the three-way expression on the two argument types. If that expression is available, its result is converted to the requested comparison category. For the ordinary comparison path, equality is tested first and then left < right. If both are false, the result is greater. Supply operands that follow this ordering. For inputs that can be unordered, use compare_partial_order_fallback.

## Example

### SIMT programming: Keep the left candidate for equivalent priorities

Each input pair holds two unsigned task codes. The upper bits encode priority and the low two bits identify the task. Lower priorities sort first, with the left task retained on ties. C++17 uses ordinary comparisons and C++20 uses the custom three-way comparison returning a weak ordering. Pairs `[(9,11), (12,5), (4,8)]` give source indices `[0,1,0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

struct PriorityCode {
    unsigned code;

    friend __aicore__ bool operator==(PriorityCode a, PriorityCode b)
    {
        return (a.code >> 2) == (b.code >> 2);
    }

    friend __aicore__ bool operator<(PriorityCode a, PriorityCode b)
    {
        return (a.code >> 2) < (b.code >> 2);
    }

#if __cplusplus >= 202002L
    friend __aicore__ asc::std::weak_ordering operator<=>(PriorityCode a, PriorityCode b)
    {
        if (a < b) {
            return asc::std::weak_ordering::less;
        }
        return b < a ? asc::std::weak_ordering::greater : asc::std::weak_ordering::equivalent;
    }
#endif
};

__global__ void pick_priority_sources(const unsigned* tasks, unsigned char* selected, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const PriorityCode left{tasks[2 * i]};
    const PriorityCode right{tasks[2 * i + 1]};
    const auto order = asc::std::compare_weak_order_fallback{}(left, right);
    selected[i] = asc::std::is_gt(order) ? 1 : 0;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
