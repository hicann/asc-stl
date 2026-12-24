# Header asc/cmath

## Usage

```cpp
#include <asc/cmath>
```

## Preconditions

Integer functions retain their value results. Respect the allowed divisors, exponents, radicands and representable result range. Pass two distinct writable output objects to `sincos`. Define `asc_stl_lib_enable_host_assertions` or `asc_stl_lib_enable_device_assertions` to terminate on violations on Host or Device respectively. The preconditions apply even with checks off. Device checks for integer functions apply to SIMD scalar code, pure SIMT kernels and SIMT VFs launched with `asc_vf_call`.

## Description

Exact scalar integer mathematics and paired sine/cosine in radians. Requires C++17 and supports C++20.

## Experimental interfaces

Follow an interface link for its prototype. Declarations are in namespace `asc` and omit compiler attributes and template enablement conditions. `UB / SIMD` denotes separate UB span and masked register overloads. The UB workspace argument `work` is reserved and accepts `{}` in this implementation.

| Interface | Execution form | Purpose |
| --- | --- | --- |
| [asc::abs](abs.md) | UB / SIMD | Computes the absolute value element by element |
| [asc::acos](acos.md) | UB | Computes the inverse cosine in radians element by element |
| [asc::acosh](acosh.md) | UB | Computes the inverse hyperbolic cosine element by element |
| [asc::asin](asin.md) | UB | Computes the inverse sine in radians element by element |
| [asc::asinh](asinh.md) | UB | Computes the inverse hyperbolic sine element by element |
| [asc::atan](atan.md) | UB | Computes the inverse tangent in radians element by element |
| [asc::atanh](atanh.md) | UB | Computes the inverse hyperbolic tangent element by element |
| [asc::ceil](ceil.md) | UB / SIMD | Computes the ceiling element by element |
| [asc::cos](cos.md) | UB | Computes the cosine of an angle in radians element by element |
| [asc::cosh](cosh.md) | UB | Computes the hyperbolic cosine element by element |
| [asc::cyl_bessel_i0](cyl_bessel_i0.md) | UB | Computes the modified Bessel function of the first kind of order zero element by element |
| [asc::erf](erf.md) | UB | Computes the error function element by element |
| [asc::erfc](erfc.md) | UB | Computes the complementary error function element by element |
| [asc::exp](exp.md) | UB / SIMD | Computes the base-e exponential element by element |
| [asc::floor](floor.md) | UB / SIMD | Computes the floor element by element |
| [asc::fractional_part](fractional_part.md) | UB | Computes the signed fractional part element by element |
| [asc::lgamma](lgamma.md) | UB | Computes the natural logarithm of the absolute value of the gamma function element by element |
| [asc::log](log.md) | UB / SIMD | Computes the natural logarithm element by element |
| [asc::log10](log10.md) | UB / SIMD | Computes the base-10 logarithm element by element |
| [asc::log2](log2.md) | UB / SIMD | Computes the base-2 logarithm element by element |
| [asc::rint](rint.md) | UB / SIMD | Computes the rounding to an integral value element by element |
| [asc::round](round.md) | UB / SIMD | Computes the rounding to the nearest integer with ties away from zero element by element |
| [asc::sin](sin.md) | UB | Computes the sine of an angle in radians element by element |
| [asc::sinh](sinh.md) | UB | Computes the hyperbolic sine element by element |
| [asc::sqrt](sqrt.md) | UB / SIMD | Computes the square root element by element |
| [asc::tan](tan.md) | UB | Computes the tangent of an angle in radians element by element |
| [asc::tanh](tanh.md) | UB | Computes the hyperbolic tangent element by element |
| [asc::trunc](trunc.md) | UB / SIMD | Computes the truncation toward zero element by element |
| [asc::fma](fma.md) | UB / SIMD | Computes the fused multiply-add of x, y and z element by element |
| [asc::fmod](fmod.md) | UB | Computes the floating-point remainder using a quotient truncated toward zero element by element |
| [asc::hypot](hypot.md) | UB | Computes the Euclidean length of the two input components element by element |
| [asc::pow](pow.md) | UB | Computes the x raised to the power y element by element |
| [asc::isfinite](isfinite.md) | UB | Computes the test for a finite value element by element |
| [asc::isinf](isinf.md) | UB | Computes the test for either infinity element by element |
| [asc::isnan](isnan.md) | UB | Computes the test for a NaN element by element |
| [asc::sincos (UB overload)](sincos_ub.md) | UB | Computes the sine and cosine of angles in radians element by element |
| [asc::unsigned_abs](unsigned_abs.md) | Scalar | Returns the magnitude of x in the matching unsigned type, including for the minimum signed input |
| [asc::round_down](round_down.md) | Scalar | Returns the largest multiple no greater than value by subtracting its remainder |
| [asc::integer_log10](integer_log10.md) | Scalar | Returns the floor of the decimal logarithm of a positive integer by repeated division by 10 |
| [asc::ceil_integer_log10](ceil_integer_log10.md) | Scalar | Returns the ceiling of the decimal logarithm for positive integers |
| [asc::mul_hi (signed overload)](mul_hi_signed.md) | Scalar | Returns the upper half of the full signed product |
| [asc::fixed_divisor](fixed_divisor.md) | SIMT | Stores a positive unsigned divisor and a precomputed reciprocal for repeated quotient and remainder queries |
| [asc::fixed_divisor::fixed_divisor](fixed_divisor_fixed_divisor.md) | SIMT | Saves divisor and computes the reciprocal at construction |
| [asc::divide_by](divide_by.md) | SIMT | Returns the unsigned quotient using a high-product estimate corrected against the dividend |
| [asc::remainder_by](remainder_by.md) | SIMT | Returns the remainder by subtracting the product of the quotient and the stored divisor from value |
| [asc::fast_divide](fast_divide.md) | SIMT | Evaluates x / y with float division |
| [asc::integer_average](integer_average.md) | SIMT | Averages two integers of the same type |
| [asc::dot_accumulate](dot_accumulate.md) | SIMT | Adds a packed dot product to initial |
| [asc::vector_value](vector_value.md) | SIMD | Wraps native SIMD register lanes used as inputs and results of masked math functions |
| [asc::vector_mask](vector_mask.md) | SIMD | Holds the participating lanes selected by first_n_mask or next_mask |
| [asc::next_mask](next_mask.md) | SIMD | Selects the next batch with the width-specific asc_update_mask instruction and updates the remaining count |
| [asc::first_n_mask](first_n_mask.md) | SIMD | Selects the leading count lanes of this register |
| [asc::mask_bits](mask_bits.md) | SIMD | Writes ones for selected lanes and zeros elsewhere in a matching unsigned register |
| [asc::mask_from_bits](mask_from_bits.md) | SIMD | Builds a predicate from the low bit in each lane |
| [asc::with_mask](with_mask.md) | SIMD | Calls operation once with mask as its argument |
| [asc::gather](gather.md) | SIMD | Uses asc_gather to load UB elements at the indices of active lanes |
| [asc::scatter](scatter.md) | SIMD | Uses asc_scatter to store register values at the UB indices of active lanes |
| [asc::load_vector](load_vector.md) | SIMD | Loads lane i from src[offset + i × stride] when its mask bit is set |
| [asc::store_vector](store_vector.md) | SIMD | Stores active lane i at dst[offset + i × stride] |
| [asc::load_interleaved_zero](load_interleaved_zero.md) | SIMD | For 16/32-bit elements, even active lane i loads src[offset + i/2] and odd lanes are excluded |

## Mainline interfaces

The table lists the baseline entry points. See the experimental guide for [use cases and Ascend implementations](../../../../guide/experimental/cmath.md).

| Interface | Purpose |
| --- | --- |
| [asc::ceil_div](ceil_div.md) | Returns the exact integer quotient rounded toward positive infinity, for all signed operand combinations. |
| [asc::floor_div](floor_div.md) | Returns the exact integer quotient rounded toward negative infinity, rather than C++ truncation toward zero. |
| [asc::round_up](round_up.md) | Returns the smallest multiple of a positive integer b that is not less than nonnegative a. |
| [asc::integer_pow](integer_pow.md) | Computes an exact nonnegative integer power, returning the base type T. |
| [asc::integer_sqrt](integer_sqrt.md) | Returns the exact floor square root r in T, satisfying the unbounded mathematical relation r² <= value < (r+1)². |
| [asc::mul_hi](mul_hi.md) | For W unsigned value bits of T, returns floor(left*right/2^W), the high W bits of the full mathematical product. |
| [asc::sincos](sincos.md) | Takes an angle in radians, writes its sine to sin_out and cosine to cos_out, and returns void. |

The integer power deduces the base and exponent independently and returns the base type. Scalar `sincos` writes through two output pointers. Each reference page specifies its preconditions, special values, accuracy and output-object requirements.
