# asc::std::array — `empty`, `size`, `max_size`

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

All three queries depend only on the fixed template argument Size. size and max_size both return Size as size_type, even if none of the stored elements has been assigned individually. empty returns true exactly when Size is zero.

## Declaration

```cpp
constexpr bool empty() const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type max_size() const noexcept;
```

## Constraints

The largest valid index for Size > 0 is size() - 1. For Size == 0 there is no valid index.

## Example

The kernel writes 6 integers to `out` in global memory. The first three outputs describe a length-three array. The final three describe a zero-length array. A true result is written as 1. Expected output `[0, 3, 3, 1, 0, 0]`.

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_capacity(__gm__ int* out)
{
    const s::array<int, 3> a{{0, 0, 0}};
    const s::array<int, 0> e{};
    out[0] = a.empty();
    out[1] = a.size();
    out[2] = a.max_size();
    out[3] = e.empty();
    out[4] = e.size();
    out[5] = e.max_size();
}
```

## Related APIs

- [Header API list](asc_std_array.md)
