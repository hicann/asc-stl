# asc::std::array — `fill`, `swap`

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

fill assigns value to every element and returns void. Member swap exchanges corresponding elements of two arrays of identical type and extent. Existing pointers into an array stay with that array and see its new values.

## Declaration

```cpp
// array<T, Size>, Size > 0
constexpr void fill(const T& value);
constexpr void swap(array& other) noexcept(is_nothrow_swappable_v<T>);

// array<T, 0>
constexpr void fill(const T& value) noexcept;
constexpr void swap(array& other) noexcept;

// namespace asc::std
template<class T, size_t Size, enable_if_t<Size == 0 || is_nothrow_swappable_v<T>, int> = 0>
constexpr void swap(array<T, Size>& left, array<T, Size>& right) noexcept(noexcept(left.swap(right)));
```

## Constraints

For positive extents the dedicated free swap overload participates when T is nothrow-swappable. For zero extent it participates regardless of that trait. Both empty member operations are no-ops on non-const element types and reject const elements when called.

## Example

The kernel writes 7 integers to `out` in global memory. Filling a gives two 7s. After member swap the saved pointer into a sees 8 and b holds two 7s. The free array overload restores the values. Filling and swapping the zero-length arrays leaves both empty. Expected output `[7, 7, 8, 14, 7, 9, 1]`.

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_modifiers(__gm__ int* out)
{
    s::array<int, 2> a{{1, 2}}, b{{8, 9}};
    int* first = a.data();
    a.fill(7);
    out[0] = a[0];
    out[1] = a[1];
    a.swap(b);
    out[2] = *first;
    out[3] = b[0] + b[1];
    s::swap<int, 2>(a, b);
    out[4] = *first;
    out[5] = b.back();
    s::array<int, 0> e{}, f{};
    e.fill(4);
    e.swap(f);
    s::swap<int, 0>(e, f);
    out[6] = e.empty() && f.empty();
}
```

## Related APIs

- [Header API list](asc_std_array.md)
