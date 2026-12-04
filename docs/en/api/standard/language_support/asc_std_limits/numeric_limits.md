# asc::std::numeric_limits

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

Header: `<asc/std/limits>`.

`asc::std::numeric_limits` provides the representable range, precision, and numeric properties of types.

Standard semantics reference: [cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits).

## Declaration

```cpp
namespace asc::std {
template<class T> class numeric_limits;
template<class T> class numeric_limits<const T>;
template<class T> class numeric_limits<volatile T>;
template<class T> class numeric_limits<const volatile T>;
} // namespace asc::std
```

The template argument `T` selects the type to inspect. These nine static member functions return `type`, which is `T` with top-level `const` and `volatile` removed. For example, `numeric_limits<const int>::max()` returns `int`.

```cpp
static constexpr type min() noexcept;
static constexpr type max() noexcept;
static constexpr type lowest() noexcept;
static constexpr type epsilon() noexcept;
static constexpr type round_error() noexcept;
static constexpr type infinity() noexcept;
static constexpr type quiet_NaN() noexcept;
static constexpr type signaling_NaN() noexcept;
static constexpr type denorm_min() noexcept;
```

### Available members

The static members of `numeric_limits<T>` require no object or function arguments. This implementation also exposes the underlying type through `type`.

| Members | Meaning |
| --- | --- |
| `is_specialized`, `is_signed`, `is_integer`, `is_exact`, `is_bounded`, `is_modulo` | Indicate specialization, support for negative values, integer representation, exactness, boundedness and modulo arithmetic. |
| `min()`, `lowest()`, `max()` | For integers min and lowest are equal. For floating-point types min is the least positive normal value, lowest is the least finite value and max is the greatest finite value. |
| `radix`, `digits`, `digits10`, `max_digits10` | The base, precision in base digits, decimal input digits preserved, and decimal digits needed to print and recover the same floating-point value. |
| `min_exponent`, `max_exponent`, `min_exponent10`, `max_exponent10` | Radix and decimal exponent limits. The least positive normal is radix to the power min_exponent−1. The largest finite value is below radix to the power max_exponent. |
| `epsilon()`, `round_error()`, `round_style` | The gap above one, the rounding-error bound in units of the last place, and the rounding style. |
| `has_infinity`, `has_quiet_NaN`, `has_signaling_NaN`, `infinity()`, `quiet_NaN()`, `signaling_NaN()` | Check availability before obtaining the matching infinity or NaN value. The example inspects the NaN encodings without floating-point arithmetic. |
| `has_denorm`, `denorm_min()`, `has_denorm_loss`, `tinyness_before` | Subnormal support, the least positive subnormal (the least positive value for a float format without subnormals, or zero for integers), whether loss of precision is reported and whether tininess is detected before rounding. |
| `is_iec559`, `traps` | Whether the type conforms to IEC 60559 and whether it reports that arithmetic can trap. |

The precision and exponent constants are int, and the `has_denorm` and `round_style` constants have the two enum types shown in this header. The remaining property flags are bool.

Both C++17 and C++20 expose the standard integral types, bool, float, double, long double and their const/volatile forms. Unspecialized user types report the default properties. The half, bfloat16_t and three FP8 specializations (E4M3, E5M2, E8M0) depend on the corresponding compiler type support. The __float128 specialization additionally requires a supported host toolchain. It is unavailable in 950 device compilation. E4M3 has no infinity, E5M2 supports infinity, and E8M0 has no sign bit. Metadata for double and long double is available at compile time. In a 950 AI Core example, evaluate their range functions at compile time.

## Constraints

- Supports all standard arithmetic types and their cv-qualified forms.

## Example

For a single-core launch, `out` must hold at least 27 `int` values. The template argument selects the type. For float, min() is the smallest positive normal value and lowest() is the most negative finite value. An 8-bit unsigned char ranges from 0 to 255. Epsilon is the gap from 1 to the next representable value. The bool, int, unsigned char and unspecialized sample cases distinguish integer properties from default values. Float uses radix 2 and 24 significant binary digits. Its decimal input and round-trip precisions are 6 and 9. The example reads its exponent limits, least subnormal, infinity and both NaN encodings. The double and long double bounds are evaluated at compile time, and the kernel writes only their integer checks. When the toolchain provides half, the last check reads its largest finite value and checks its 16-bit encoding 0x7bff. Other configurations check the binary32 encoding of the float maximum. Expected output: `[1, 0, 255, 1, 1, 1, 1, 0, 1, 2, 24, 6, 9, -125, 128, -37, 38, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`.

```cpp
#include <asc/std/limits>
#include <asc/std/type_traits>
#include <asc/std/bit>

namespace s = asc::std;

namespace {
struct sample { int member; };
using D = s::numeric_limits<double>;
using L = s::numeric_limits<long double>;
constexpr bool double_bounds = D::min() > 0 && D::lowest() == -D::max() && D::epsilon() > 0;
constexpr bool long_double_bounds = L::min() > 0 && L::lowest() == -L::max() && L::epsilon() > 0;

#if CANN_ASC_STL_DETAIL_HAS_HALF()
static_assert(s::numeric_limits<half>::digits == 11);
#endif
#if CANN_ASC_STL_DETAIL_HAS_BFLOAT16()
static_assert(s::numeric_limits<bfloat16_t>::digits == 8);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FP8_E4M3()
static_assert(!s::numeric_limits<float8_e4m3_t>::has_infinity);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FP8_E5M2()
static_assert(s::numeric_limits<float8_e5m2_t>::has_infinity);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FP8_E8M0()
static_assert(!s::numeric_limits<float8_e8m0_t>::is_signed);
#endif
#if CANN_ASC_STL_DETAIL_HAS_FLOAT128()
static_assert(s::numeric_limits<__float128>::digits == 113);
#endif
}

extern "C" __global__ __vector__ void example_limits_numeric_limits(__gm__ int* out)
{
    using F = s::numeric_limits<float>;
    using U = s::numeric_limits<unsigned char>;
    out[0] = F::min() > 0.0f && F::lowest() < 0.0f;
    out[1] = U::min();
    out[2] = U::max();
    out[3] = F::epsilon() > 0.0f && F::has_infinity;
    using I = s::numeric_limits<int>;
    using B = s::numeric_limits<bool>;
    using X = s::numeric_limits<sample>;
    static_assert(s::is_same_v<typename s::numeric_limits<const volatile int>::type, int>);
    out[4] = B::is_specialized && B::min() == false && B::max() == true && B::digits == 1;
    out[5] = I::is_integer && I::is_exact && I::is_signed && I::is_bounded;
    out[6] = U::is_modulo && !I::is_modulo;
    out[7] = X::is_specialized;
    out[8] = X::digits == 0 && X::max().member == 0;
    out[9] = F::radix;
    out[10] = F::digits;
    out[11] = F::digits10;
    out[12] = F::max_digits10;
    out[13] = F::min_exponent;
    out[14] = F::max_exponent;
    out[15] = F::min_exponent10;
    out[16] = F::max_exponent10;
    out[17] = F::round_error() == 0.5F && F::round_style == s::round_to_nearest;
    out[18] = F::has_denorm == s::denorm_present && s::bit_cast<unsigned>(F::denorm_min()) == 1U;
    out[19] = F::is_iec559 && !F::has_denorm_loss && !F::tinyness_before && !F::traps;
    out[20] = F::has_infinity && s::bit_cast<unsigned>(F::infinity()) == 0x7f800000U;
    const unsigned quiet = s::bit_cast<unsigned>(F::quiet_NaN());
    const unsigned signal = s::bit_cast<unsigned>(F::signaling_NaN());
    out[21] = F::has_quiet_NaN && (quiet & 0x7fc00000U) == 0x7fc00000U;
    out[22] = F::has_signaling_NaN && (signal & 0x7fc00000U) == 0x7f800000U &&
              (signal & 0x003fffffU) != 0;
    out[23] = s::numeric_limits<const int>::digits == 31 && s::numeric_limits<volatile int>::digits == 31;
    out[24] = double_bounds && D::digits == 53;
    out[25] = long_double_bounds && L::digits >= D::digits;
#if CANN_ASC_STL_DETAIL_HAS_HALF()
    out[26] = s::bit_cast<unsigned short>(s::numeric_limits<half>::max()) == 0x7bffU;
#else
    out[26] = s::bit_cast<unsigned>(F::max()) == 0x7f7fffffU;
#endif
}
```

## Related APIs

- [API list for this header](asc_std_limits.md)
