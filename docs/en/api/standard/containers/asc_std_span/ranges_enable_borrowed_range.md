# asc::std::ranges::enable_borrowed_range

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

Header: `<asc/std/span>`.

A span is registered as a borrowed range. Destroying the view object leaves its iterators valid as long as the underlying storage remains alive.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Declaration

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_borrowed_range<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## Constraints

The template parameter `T` is the element type, and `Extent` is the element count or `dynamic_extent`. This library provides the Boolean query in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. Fixed and dynamic spans both opt in as borrowed ranges. The owning array does not. The temporary span is destroyed after begin() returns, but its backing array is alive, so kept[1] changes the second element to −3. Expected output: `[1, 1, 0, -3]`.

```cpp
#include <asc/std/span>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_ranges_enable_borrowed_range(__gm__ int* out)
{
    using s::ranges::enable_borrowed_range;
    out[0] = enable_borrowed_range<s::span<int, 0>>;
    out[1] = enable_borrowed_range<s::span<const int>>;
    out[2] = enable_borrowed_range<s::array<int, 2>>;
    int data[] = {4, 8};
    int* kept = s::span<int, 2>(data).begin();
    kept[1] = -3;
    out[3] = data[1];
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
