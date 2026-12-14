# asc::std::weak_ordering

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

`asc::std::weak_ordering` represents the comparison result of a weak ordering relation.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Declaration

```cpp
namespace asc::std {
class weak_ordering {
public:
    static const weak_ordering less, equivalent, greater;
    constexpr explicit weak_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
    constexpr operator partial_ordering() const noexcept;
};

constexpr bool operator==(weak_ordering left, weak_ordering right) noexcept;
constexpr bool operator==(weak_ordering result, void*) noexcept;
constexpr bool operator==(void*, weak_ordering result) noexcept;
constexpr bool operator!=(weak_ordering left, weak_ordering right) noexcept;
constexpr bool operator!=(weak_ordering result, void*) noexcept;
constexpr bool operator!=(void*, weak_ordering result) noexcept;
constexpr bool operator<(weak_ordering result, void*) noexcept;
constexpr bool operator<(void*, weak_ordering result) noexcept;
constexpr bool operator<=(weak_ordering result, void*) noexcept;
constexpr bool operator<=(void*, weak_ordering result) noexcept;
constexpr bool operator>(weak_ordering result, void*) noexcept;
constexpr bool operator>(void*, weak_ordering result) noexcept;
constexpr bool operator>=(weak_ordering result, void*) noexcept;
constexpr bool operator>=(void*, weak_ordering result) noexcept;
} // namespace asc::std
```

## Constraints

Objects may have different payloads yet occupy an equivalent position when ordering uses only a key. The named objects encode less as −1, equivalent as 0 and greater as 1. The explicit constructor accepts a signed char and value() returns that byte unchanged. Use the named constants for comparison outcomes.

Equality between two instances of this category compares their stored codes. For comparisons against zero, use the integer literal 0 or nullptr. The zero-side parameter has type void*. A negative result means the left input preceded the right input in the original comparison.

## Example

### SIMT programming: Identify pixels in the same quantization bin

Each thread checks two 8-bit pixels. It discards the low four bits before comparing the quantization bins for equivalence. Distinct intensities can be equivalent; for instance 16 and 31 are both in bin 1. Pairs `[(16,31), (31,32), (255,240)]` produce `[1,0,1]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void group_intensity_bins(const unsigned char* pixels, unsigned char* same_bin, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned left_bin = pixels[2 * i] >> 4;
    const unsigned right_bin = pixels[2 * i + 1] >> 4;
    const asc::std::weak_ordering order = asc::std::compare_weak_order_fallback{}(left_bin, right_bin);
    same_bin[i] = order == asc::std::weak_ordering::equivalent;
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
