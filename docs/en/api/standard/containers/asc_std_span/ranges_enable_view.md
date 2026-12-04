# asc::std::ranges::enable_view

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

Both fixed- and dynamic-extent spans are registered as views. Copying the view copies its pointer and extent information without copying any elements.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Declaration

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_view<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## Constraints

The template parameter `T` is the element type, and `Extent` is the element count or `dynamic_extent`. This library provides the Boolean query in both C++17 and C++20.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. Both fixed and dynamic spans opt in as views. The owning array does not. Copying a span copies the view descriptor, so writing 9 through the copy also changes the value read through the original span and array. Expected output: `[1, 1, 0, 9, 9]`.

```cpp
#include <asc/std/span>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_ranges_enable_view(__gm__ int* out)
{
    using s::ranges::enable_view;
    out[0] = enable_view<s::span<int, 0>>;
    out[1] = enable_view<s::span<const int>>;
    out[2] = enable_view<s::array<int, 2>>;
    int data[] = {1, 2};
    s::span<int> view(data);
    auto copy = view;
    copy.back() = 9;
    out[3] = view.back();
    out[4] = data[1];
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
