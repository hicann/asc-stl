# Minimum-width integer types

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

Include `<asc/std/cstdint>`.

Each pair contains one signed and one unsigned integer type with at least the indicated width. A least type uses the smallest available integer storage that satisfies its width requirement.

## Declaration

These are type aliases. Qualify their names with asc::std:: in variable declarations and template arguments.

`asc::std::int_least8_t`, `asc::std::uint_least8_t`, `asc::std::int_least16_t`, `asc::std::uint_least16_t`, `asc::std::int_least32_t`, `asc::std::uint_least32_t`, `asc::std::int_least64_t`, `asc::std::uint_least64_t`

## Constraints

The suffix is a minimum-width requirement. Use intN_t or uintN_t when an exact storage width is required. Distinct aliases can refer to the same underlying integer type.

## Example

The kernel writes 8 integers to `out` in global memory. The outputs follow widths 8, 16, 32 and 64, with the signed type first in each pair. Every slot checks signedness and the minimum number of representable bits. For a signed type the check adds the sign bit to the value-bit count from numeric_limits. Expected output is `[1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;
template <class T, int Width, bool Signed>
inline constexpr bool fits_width =
    s::numeric_limits<T>::is_integer && s::numeric_limits<T>::is_signed == Signed &&
    s::numeric_limits<T>::digits + (Signed ? 1 : 0) >= Width;

extern "C" __global__ __vector__ void example_cstdint_least_width_types(__gm__ int* out)
{
    out[0] = fits_width<s::int_least8_t, 8, true>;
    out[1] = fits_width<s::uint_least8_t, 8, false>;
    out[2] = fits_width<s::int_least16_t, 16, true>;
    out[3] = fits_width<s::uint_least16_t, 16, false>;
    out[4] = fits_width<s::int_least32_t, 32, true>;
    out[5] = fits_width<s::uint_least32_t, 32, false>;
    out[6] = fits_width<s::int_least64_t, 64, true>;
    out[7] = fits_width<s::uint_least64_t, 64, false>;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
