# `<asc/cmath>` experimental interface

See the [per-interface reference](../../api/extension/bit_math_numeric_random/asc_cmath/asc_cmath.md) for declarations, constraints and examples.

Use C++17 or C++20 and place the repository’s `experimental/include` before `include` on the include path.

## Choosing an interface

| Task | Standard `<asc/std/cmath>` | Extension `<asc/cmath>` |
| --- | --- | --- |
| Count tiles or align an integer offset | `ceil` takes a floating-point value after division. | `ceil_div(130, 64) == 3`. Directed integer division stays exact, including for signed inputs. `round_down` and `round_up` align a nonnegative value to a positive multiple. |
| Compute square roots | `asc::std::sqrt(x)` returns a scalar floating-point result. | `integer_sqrt(15) == 3`. A masked register overload computes selected lanes. A UB overload writes as many results as there are elements in the input span. |
| Compute a fused multiply-add | `asc::std::fma(x, y, z)` takes three scalars. | Register and UB overloads operate on corresponding elements. |

The baseline extension already provides directed division, upward alignment, integer powers and roots, unsigned high multiplication, and scalar `sincos`. The experimental entry adds downward alignment, unsigned absolute value, signed high multiplication, decimal integer logs, SIMT utilities, and register and UB overloads.

## Integer operations and scalar functions

- `ceil_div` and `floor_div` take two integers of the same type. The divisor must be nonzero and the quotient must fit the return type. The unsigned result of `unsigned_abs` can represent the magnitude of the most negative signed integer.
- When a SIMT thread reuses a positive unsigned divisor, construct a `fixed_divisor<UInt>` once. Pass it to `divide_by` for the quotient or `remainder_by` for the remainder.
- Scalar `asc::sincos(x, &s, &c)` takes an angle in radians and writes its sine to `s` and cosine to `c`. The `float` overload supports Host and pure SIMT. The `double` overload runs on Host, and `long double` support depends on the Host configuration.

## Ascend implementation

| Operation | Implementation |
| --- | --- |
| Integer functions | Remainder subtraction for downward alignment, repeated integer division for decimal logs, unsigned subtraction for absolute value, and partial products with carry for a 64-bit high product. Signed high multiplication corrects the unsigned result for the signs. |
| SIMT utilities | `integer_average` combines half-quotients and adjusts the remainder for the chosen rounding mode. Packed dot products use shifts, masks and integer multiply-adds. The 8-bit form multiplies four byte pairs. The 16-bit form multiplies two halfwords by the low or high byte pair of the second operand. `fast_divide` uses floating-point division. |
| SIMD register functions | `abs/sqrt/exp/log` use `asc_abs/asc_sqrt/asc_exp/asc_ln`. `log2/log10` scale the natural log with `asc_mul_scalar`. Rounding uses `asc_ceil/asc_floor/asc_rint/asc_round/asc_trunc`. `fma` initializes the accumulator with the third argument and calls `asc_fma`. |
| UB arithmetic | `asc_vf_call` launches a SIMT function over element indices. Unary operations use `fabsf/sqrtf/expf/logf/log2f/log10f` and `ceilf/floorf/rintf/roundf/truncf`. The fractional part subtracts the truncated value. |
| UB trigonometric and special functions | Trigonometric, inverse and hyperbolic functions call their single-precision SIMT counterparts. Paired sine and cosine compute both outputs. Special functions call `erff/erfcf/lgammaf/cyl_bessel_i0f`. |
| Multiple UB inputs and classification | `pow/fmod/hypot/fma` call `powf/fmodf/hypotf/fmaf`. `isfinite/isinf/isnan` write one byte, 0 or 1, per input. |

### Signatures and execution conditions

These prototypes are in `namespace asc` and omit compiler attributes and integer overload constraints. In `round_down(value, multiple)` both arguments have the same integer type. Supply a nonnegative value and a positive alignment unit. The result is the greatest multiple no larger than the value.

```cpp
template<class T> constexpr T round_down(T value, T multiple) noexcept;
template<class T> vector_value<T> sqrt(vector_value<T> input, vector_mask active) noexcept;
template<class T> void sqrt(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte> work) noexcept;
```

The device math overloads target the 950 AIV. UB inputs and outputs must have equal lengths and 32-byte-aligned starts when nonempty. Supported input types are float and native half. Half values are converted to float for computation and converted back for a half output. An empty workspace is sufficient. Use separate source and output buffers for paired UB sine and cosine.

The register overload `sqrt(input, active)` returns a `vector_value<T>` for the selected lanes. To compute 130 elements, call `sqrt(dst, x, {})` with both spans of length 130. The UB overload returns `void` and writes the output spans. On the 950 AIV, provide equally sized inputs and outputs with 32-byte aligned starting addresses for nonempty spans. All-empty spans are a no-op. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

For 130 floats and 64 lanes per register, the third register needs two lanes. Pass `first_n_mask<float>(2)` to `load_vector`, `sqrt` and `store_vector` for this final group. For an entire UB buffer, the span overload takes the full length of 130.

[Ascend SIMT math functions](https://gitcode.com/cann/asc-devkit/blob/634529fdbc4e2c04912bf7c24781fff297b79dcb/include/simt_api/math_functions.h) · [Ascend VF invocation](https://gitcode.com/cann/asc-devkit/blob/634529fdbc4e2c04912bf7c24781fff297b79dcb/include/simt_api/common_functions.h)

### Examples

```cpp
#include <asc/cmath>

static_assert(asc::ceil_div(130, 64) == 3);
static_assert(asc::floor_div(-7, 3) == -3);

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && !defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
__aicore__ inline void roots(__ubuf__ float* out, __ubuf__ const float* in, unsigned n)
{
    asc::sqrt<float>({out, n}, {in, n}, {});
}
#endif
```
