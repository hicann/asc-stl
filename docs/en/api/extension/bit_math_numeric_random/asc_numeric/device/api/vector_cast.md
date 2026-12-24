# `asc::vector_cast`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Convert UB elements or register lanes with the specified rounding and saturation policies.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
__aicore__ execution_status vector_cast(asc::std::span<asc_stl_lib_simt_ubuf To> dst, asc::std::span<asc_stl_lib_simt_ubuf const From> src) noexcept;

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
__simd_callee__ vector_value<To> vector_cast(vector_value<From> src, unsigned part, vector_mask active) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `src` | Register or view supplying input elements. |
| `part` | Ignored for equal widths. For unequal widths, use 0 through the width ratio minus one. An out-of-range value returns an all-zero register. |
| `active` | Mask selecting participating lanes at the input element width. |

## Return value

The UB overload returns `execution_status`. Use the output when `success()` is true. On failure, inspect `code()`. An unsupported combination of types or conversion modes returns `unsupported` without writing `dst`. Supported conversions require equal view lengths. Defining `asc_stl_lib_enable_device_assertions` makes a length mismatch terminate execution. This diagnostic is off by default. The caller must always supply equal lengths.

The register overload returns the result vector directly.

## Constraints

`rounded_cast<To>(value)` defaults to nearest-even, so 2.5 and 3.5 convert to integers 2 and 4. The rounding selection applies only to floating-to-integer conversions. Directed rounding and nearest-even use single-precision CANN SIMT math. Use a `float` input to retain source precision. Supply a finite input whose rounded or truncated value fits the destination integer. NaN, infinity and out-of-range values have no saturation or error result. Register and UB `vector_cast` default to `nearest_even` and saturation `none`.

## Example

### Store quantized pixels with saturation

The quantizer has already rounded its pixels to int32_t. The UB overload processes a whole tile described by the two spans. finite clips each integer to the uint8_t range, yielding [0,0,127,255] for [-4,0,127,300]. The register overload additionally takes part and active to control placement of narrowed lanes.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status store_pixels(__ubuf__ unsigned char* pixels,
                                                     __ubuf__ const int* quantized, unsigned count)
{
    return asc::vector_cast<unsigned char, asc::rounding_mode::nearest_even, asc::saturation_mode::finite>(
        asc::std::span(pixels, count), asc::std::span(quantized, count));
}
#endif
```

[Full operator context](../../../../../../guide/experimental/numeric.md)

### Round pixels to integers in a VF

Process 1 to 64 floats in UB. Inputs are finite and each rounded result fits in an int. Both element types are 32 bits, so pass part 0 and enable only valid lanes. The default round-to-nearest-even maps [1.5,2.5,3.5] to [2,2,4].

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void round_pixels(__ubuf__ const float* src, __ubuf__ int* dst, unsigned n)
{
    auto active = asc::first_n_mask<float>(n);
    auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(src, n), 0, 1, active);
    auto rounded = asc::vector_cast<int>(x, 0, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf int>(dst, n), 0, 1, rounded, active);
}
#endif
```

[Full operator context](../../../../../../guide/experimental/numeric.md)

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/cast.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
