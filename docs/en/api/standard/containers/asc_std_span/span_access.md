# asc::std::span access, size, and iteration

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

A span observes contiguous elements. All these observers can be called on a const view.

## Declaration

```cpp
constexpr pointer data() const noexcept;
constexpr reference front() const noexcept;
constexpr reference back() const noexcept;
constexpr reference operator[](size_type index) const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type size_bytes() const noexcept;
constexpr bool empty() const noexcept;
constexpr iterator begin() const noexcept;
constexpr iterator end() const noexcept;
constexpr reverse_iterator rbegin() const noexcept;
constexpr reverse_iterator rend() const noexcept;
```

## Constraints

front() and back() require at least one element. operator[] requires index < size(). end() and rend() mark the ends of their ranges. The caller checks bounds when using device code.

## Example

Run on one AI Core with room for 11 int values at out in global memory. The two views share an array. Writing 11 through the mutable element type is visible through the read-only view. Forward distance, reverse traversal, byte count and the empty slice are checked explicitly. The last check combines element positions, byte counts and forward and reverse traversal across both view types, as well as an empty slice. Expected output: `[1, 3, 11, 7, 3, 1, 0, 3, 7, 1, 1]`.

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_span_access(__gm__ int* out)
{
    int a[] = {3, 5, 7};
    const s::span<int, 3> fixed(a);
    const s::span<const int> read(fixed);
    fixed[1] = 11;
    out[0] = read.data() == a;
    out[1] = read.front();
    out[2] = read[1];
    out[3] = read.back();
    out[4] = static_cast<int>(fixed.size());
    out[5] = read.size_bytes() == 3 * sizeof(int);
    out[6] = fixed.empty();
    out[7] = static_cast<int>(fixed.end() - fixed.begin());
    out[8] = *read.rbegin();
    out[9] = read.rend().base() == read.begin();
    out[10] = fixed.first(0).empty() && fixed.data() == a && fixed.front() == 3 && fixed.back() == 7
        && fixed.size_bytes() == sizeof(a) && *fixed.rbegin() == 7 && fixed.rend().base() == a
        && !read.empty() && read.size() == 3 && read.end() - read.begin() == 3;
}
```

## Related APIs

- [asc::std::span](span.md)
- [API list for this header](asc_std_span.md)
