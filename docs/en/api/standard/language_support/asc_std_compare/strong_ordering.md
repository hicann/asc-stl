# asc::std::strong_ordering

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

`asc::std::strong_ordering` represents the comparison result of a strong ordering relation.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

```cpp
namespace asc::std {
class strong_ordering {
public:
    static const strong_ordering less, equal, equivalent, greater;
    constexpr explicit strong_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
    constexpr operator weak_ordering() const noexcept;
    constexpr operator partial_ordering() const noexcept;
};

constexpr bool operator==(strong_ordering left, strong_ordering right) noexcept;
constexpr bool operator==(strong_ordering result, void*) noexcept;
constexpr bool operator==(void*, strong_ordering result) noexcept;
constexpr bool operator!=(strong_ordering left, strong_ordering right) noexcept;
constexpr bool operator!=(strong_ordering result, void*) noexcept;
constexpr bool operator!=(void*, strong_ordering result) noexcept;
constexpr bool operator<(strong_ordering result, void*) noexcept;
constexpr bool operator<(void*, strong_ordering result) noexcept;
constexpr bool operator<=(strong_ordering result, void*) noexcept;
constexpr bool operator<=(void*, strong_ordering result) noexcept;
constexpr bool operator>(strong_ordering result, void*) noexcept;
constexpr bool operator>(void*, strong_ordering result) noexcept;
constexpr bool operator>=(strong_ordering result, void*) noexcept;
constexpr bool operator>=(void*, strong_ordering result) noexcept;
} // namespace asc::std
```

## Constraints

Distinct values that compare equal have the same ordering identity. Both equal and equivalent have code 0. The named objects encode less as −1, equivalent as 0 and greater as 1. The explicit constructor accepts a signed char and value() returns that byte unchanged. Use the named constants for comparison outcomes.

Equality between two instances of this category compares their stored codes. For comparisons against zero, use the integer literal 0 or nullptr. The zero-side parameter has type void*. A negative result means the left input preceded the right input in the original comparison.

## Example

### SIMT programming: Select a merge action for sorted sparse indices

Each thread compares the current indices of two sorted sparse streams. The smaller index can be emitted first. Equal indices denote values in the same column that should be combined. Actions 0, 1 and 2 mean take left, take right and combine. Pairs `[(2,5), (7,3), (4,4)]` yield `[0,1,2]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void sparse_merge_actions(const unsigned* columns, unsigned char* action, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::strong_ordering order =
        asc::std::compare_strong_order_fallback{}(columns[2 * i], columns[2 * i + 1]);
    action[i] = order == asc::std::strong_ordering::equal ? 2 : order < 0 ? 0 : 1;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
