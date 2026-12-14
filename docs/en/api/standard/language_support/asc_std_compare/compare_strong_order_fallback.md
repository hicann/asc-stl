# asc::std::compare_strong_order_fallback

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

`asc::std::compare_strong_order_fallback` is a comparison function object type. Its call operator prefers an available three-way comparison, and otherwise synthesizes an `asc::std::strong_ordering` from `==` and `<`.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

Call a default-constructed function object, for example `compare_strong_order_fallback{}(left, right)`.

```cpp
namespace asc::std {
struct compare_strong_order_fallback {
    template <class T, class U>
    [[nodiscard]] constexpr strong_ordering operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## Parameters

Both arguments are forwarding references. `T` is deduced from the first operand, `left`, and `U` from the second, `right`. Their types may differ. The result orders `left` relative to `right`.

## Return Value

Returns `strong_ordering`. Compare the result against the named values `less`, `equal`, `greater`.

## Constraints

In C++17, the comparator uses the element operators. In C++20 it first tries the three-way expression on the two argument types. If that expression is available, its result is converted to the requested comparison category. For the ordinary comparison path, equality is tested first and then left < right. If both are false, the result is greater. Supply operands that follow this ordering. For inputs that can be unordered, use compare_partial_order_fallback.

## Example

### SIMT programming: Choose a sparse coordinate in row-major order

Each record contains two (row, column) coordinates stored in four integers. One thread selects the earlier coordinate in row-major order and takes the left one on ties. The coordinate type supplies ordinary equality and less-than operators for the fallback. Pairs `[(2,7;1,8), (3,1;3,4), (4,0;4,0)]` produce source indices `[1,0,0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

struct TileCoordinate {
    int row;
    int col;

    friend __aicore__ bool operator==(TileCoordinate a, TileCoordinate b)
    {
        return a.row == b.row && a.col == b.col;
    }

    friend __aicore__ bool operator<(TileCoordinate a, TileCoordinate b)
    {
        return a.row < b.row || (a.row == b.row && a.col < b.col);
    }
};

__global__ void choose_coordinate(const int* coordinates, unsigned char* selected, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* pair = coordinates + 4 * i;
    const TileCoordinate left{pair[0], pair[1]};
    const TileCoordinate right{pair[2], pair[3]};
    const auto order = asc::std::compare_strong_order_fallback{}(left, right);
    selected[i] = order > 0 ? 1 : 0;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
