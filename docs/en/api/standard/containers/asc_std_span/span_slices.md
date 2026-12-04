# asc::std::span::first, last, subspan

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

first returns a prefix, last a suffix, and subspan a slice starting at an offset. Each result still refers to the original storage.

## Declaration

```cpp
template<size_t Count> constexpr span<T, Count> first() const noexcept;
constexpr span<T, dynamic_extent> first(size_type count) const noexcept;
template<size_t Count> constexpr span<T, Count> last() const noexcept;
constexpr span<T, dynamic_extent> last(size_type count) const noexcept;
template<size_t Offset, size_t Count = dynamic_extent> constexpr auto subspan() const noexcept;
constexpr span<T, dynamic_extent> subspan(size_type offset, size_type count = dynamic_extent) const noexcept;
```

## Constraints

Count is an element count, and Offset is measured from the start. offset may equal size(); an explicit count must fit within size()−offset. Omitting the count takes the remaining suffix. A template subspan has static extent Count when specified. With an omitted Count, a fixed source of extent N gives N−Offset, while a dynamic source gives dynamic_extent. Check runtime bounds before calling on device.

## Example

Run on one AI Core with room for 11 int values at out in global memory. Four ints demonstrate the template and runtime prefix, suffix and middle forms. The example checks the inferred static extent and two empty suffixes. Writing −4 through the middle slice updates the original array. The fixed and dynamic views also take the same first, last and middle pairs with each overload. Expected output: `[4, 4, 6, 6, 6, 6, 1, 1, 1, 1, -4]`.

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_span_slices(__gm__ int* out)
{
    int a[] = {2, 4, 6, 8};
    s::span<int, 4> f(a);
    s::span<int> d(f);
    out[0] = f.first<2>().back();
    out[1] = d.first(2).back();
    out[2] = d.last<2>().front();
    out[3] = f.last(2).front();
    out[4] = f.subspan<1, 2>().back();
    out[5] = d.subspan(1, 2).back();
    out[6] = decltype(f.subspan<1>())::extent == 3;
    out[7] = decltype(d.subspan<1>())::extent == s::dynamic_extent;
    out[8] = decltype(d.subspan<1, 2>())::extent == 2;
    out[9] = d.subspan(d.size()).empty() && f.subspan<4, 0>().empty()
        && d.first<2>().back() == 4 && f.first(2).back() == 4
        && f.last<2>().front() == 6 && d.last(2).front() == 6
        && d.subspan<1, 2>().back() == 6 && f.subspan(1, 2).back() == 6;
    auto middle = d.subspan(1, 2);
    middle.front() = -4;
    out[10] = a[1];
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
