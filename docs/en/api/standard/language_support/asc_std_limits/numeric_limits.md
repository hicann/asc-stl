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
| `has_infinity`, `has_quiet_NaN`, `has_signaling_NaN`, `infinity()`, `quiet_NaN()`, `signaling_NaN()` | Check availability before obtaining the matching infinity or NaN value. |
| `has_denorm`, `denorm_min()`, `has_denorm_loss`, `tinyness_before` | Subnormal support, the least positive subnormal (the least positive value for a float format without subnormals, or zero for integers), whether loss of precision is reported and whether tininess is detected before rounding. |
| `is_iec559`, `traps` | Whether the type conforms to IEC 60559 and whether it reports that arithmetic can trap. |

The precision and exponent constants are int, and the `has_denorm` and `round_style` constants have the two enum types shown in this header. The remaining property flags are bool.

Both C++17 and C++20 expose the standard integral types, bool, float, double, long double and their const/volatile forms. Unspecialized user types report the default properties. The half, bfloat16_t and three FP8 specializations (E4M3, E5M2, E8M0) depend on the corresponding compiler type support. The __float128 specialization additionally requires a supported host toolchain. It is unavailable in 950 device compilation. E4M3 has no infinity, E5M2 supports infinity, and E8M0 has no sign bit. Metadata for double and long double is available at compile time. In a 950 AI Core example, evaluate their range functions at compile time.

## Constraints

- Supports all standard arithmetic types and their cv-qualified forms.

## Example

### SIMD programming · initialize block maxima

For max pooling over finite floats, initialize each channel maximum with `lowest()` so negative inputs can update it. Each vector core owns eight channels. Provide a 32-byte-aligned output with eight floats per core.

```cpp
#include <asc/std/limits>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_max_seed(__ubuf__ float* tile)
{
    unsigned lanes = 8;
    vector_bool active = asc_update_mask_b32(lanes);
    vector_float seed;
    asc_duplicate_scalar(seed, asc::std::numeric_limits<float>::lowest(), active);
    asc_storealign(tile, seed, active);
}

__global__ __vector__ void init_channel_max(__gm__ float* output)
{
    asc_init();
    __ubuf__ float tile[8];
    fill_max_seed(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + block_idx * 8, tile, sizeof(tile));
    asc_sync();
}
```

Launching two cores writes the lowest finite float to all 16 positions. For floating-point types, `min()` gives the smallest positive normal value, which would yield an incorrect maximum for all-negative input.

### SIMT programming · saturate integer pixels to bytes

Each thread handles one integer pixel. The destination type supplies the inclusive conversion limits through `min()` and `max()`. Provide separate input and output buffers of `count` elements and cover all pixels with a one-dimensional grid.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include <asc/std/limits>

__global__ void saturate_pixels(const int* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr int lo = asc::std::numeric_limits<unsigned char>::min();
    constexpr int hi = asc::std::numeric_limits<unsigned char>::max();
    output[i] = static_cast<unsigned char>(asc::std::clamp(input[i], lo, hi));
}
```

Input `[-3, 0, 128, 255, 300]` produces `[0, 0, 128, 255, 255]`.

## Related APIs

- [API list for this header](asc_std_limits.md)
