# `asc::numeric_convert`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Convert one scalar under explicit policies. Include `<asc/numeric_types>`.

The experimental `asc::pack_int4` and `asc::unpack_int4` convert between 64 INT32 lanes and 32 packed bytes on the AIV. Both use a B32 mask and clear inactive positions. `is_numeric_conversion_supported_v` covers scalar `numeric_convert` only. See [SIMD register examples and Ascend APIs](../../../../../../experimental/docs/en/numeric_types.md).

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class To, rounding_mode R = rounding_mode::nearest_even,
         saturation_mode S = saturation_mode::none, class From>
To numeric_convert(From value) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `To` | Destination value type, explicitly supplied. |
| `From` | Source type. Deduced from `value` for the function, explicit for the query. |
| `R` | [Rounding direction](rounding_mode.md), default `nearest_even`. |
| `S` | [Saturation policy](saturation_mode.md), default `none`. |
| `value` | Source number or initialized wrapper. Apply `from_bits` to raw codes first. |

## Result

Returns `To` by value. The tables list supported uses of one template by header. There is no output pointer, status code, UB view or register overload.

### Experimental header

The experimental header converts eight low-precision floating-point scalars to and from `float` on the host and in Ascend 950 SIMT and SIMD scalar code. Place `experimental/include` before `include`. Use C++17 or C++20 with strict floating point and target `dav-3510` for kernels.

| Target or direction | Rounding R / saturation S | Numerical behavior |
| --- | --- | --- |
| `float16`, `bfloat16` | All four modes / `none` | Pure SIMT uses SDK FP16 and BF16 conversions. Other paths use integer encoding. |
| `float8_e4m3fn`, `float8_e5m2` | `nearest_even` / `none` or `finite` | Finite maxima are 448 and 57344. Overflow with `none` yields NaN and signed infinity respectively. `finite` clamps overflow and maps NaN to zero. |
| `float8_e8m0` | `nearest_even`, `toward_zero`, `toward_positive` / `none` or `finite` | Unsigned powers of two. Zero maps to 2^-127. Negative values and NaNs map to code 255. Nearest uses numerical distance and even codes on ties. Exponent overflow produces code 255 with `none` and 254 with `finite`. |
| `hifloat8` | `nearest_even` / `none` or `finite` | Variable exponent and fraction widths, one zero, NaN code 0x80 and infinity codes 0x6f and 0xef. `finite` clamps overflow to ±32768. |
| `float4_e2m1`, `float4_e1m2` | `nearest_even` / `none` or `finite` | The low nibble of one byte holds the scalar. Both policies clamp to ±6 or ±1.75 respectively and map NaN to zero. |
| Floating wrapper → `float` | `nearest_even` / `none` | Recover the value. NaN payloads may change. |
| `asc::std::int32_t` → `int4` | `nearest_even` / `finite` | Clamp to [−8, 7] before encoding. |
| `int4` → `asc::std::int32_t` | `nearest_even` / `none` | Sign-extend the four-bit two’s complement. |

`numeric_convert<To, R, S>(value)` deduces the source type. The defaults are `nearest_even` and `none`. Direct floating-wrapper conversions widen finite inputs exactly to `float` before rounding for the destination. Same-type conversions preserve bits. Use `pack_elements` and `unpack_element` for the two codes in an `x2` format. Defining `__FAST_MATH__` disables all pairs.

Pure SIMT uses `__float2half_{rn,rz,ru,rd}`, `__float2bfloat16_{rn,rz,ru,rd}`, `__half2float` and `__bfloat162float`. The suffixes mean nearest even, toward zero, toward positive infinity and toward negative infinity. Scalar FP8, HiFloat8 and FP4 are emulated. Native mappings transfer the bit representation only.

### Installed header

F denotes one of `float16`, `bfloat16`, `float8_e4m3fn` and `float8_e5m2`. All four directions are accepted. Only floating-point narrowing requires rounding.

| From → To | S | Result |
| --- | --- | --- |
| `float` → F | `none` or `finite` | Round according to `R` and handle overflow according to `S`. |
| F → `float` | `none` or `finite` | Expand finite values exactly. `finite` maps infinity to the largest finite `float` of the same sign. |
| `asc::std::int32_t` → `int4` | `finite` only | Clamp to [−8, 7] and store four-bit two's complement. |
| `int4` → `asc::std::int32_t` | `none` or `finite` | Return codes 0 through 7 directly and subtract 16 from codes 8 through 15. |

Other pairs are unavailable, including identity conversions, `double`, direct wrapper-to-wrapper conversions, E8M0, HiFloat8 and pairs. Expand FP16 to `float` before converting to BF16.

### Calls shared by both headers

The calls below use names in `asc`. Here `x` is a `float`, `h` a `float16`, `n` an `asc::std::int32_t` and `q` an `int4`.

| Call | Result |
| --- | --- |
| `numeric_convert<float16>(x)` | For `x = 1.5f` the FP16 code is `0x3e00`. |
| `numeric_convert<float>(h)` | Returns `1.5f` for `h` with code `0x3e00`. |
| `numeric_convert<int4, rounding_mode::nearest_even, saturation_mode::finite>(n)` | For `n = -9` the code is `0x8`. Omitting the third template argument fails to compile. |
| `numeric_convert<asc::std::int32_t>(q)` | Returns −8 for `q` with code `0x8`. |

## Constraints

Use unqualified value types without references and valid enumerators. Floating-point conversion requires IEEE binary32 and strict floating-point compilation. With `__FAST_MATH__` the installed header disables floating-point conversions. The experimental header also disables integer conversions. Unsupported combinations are excluded from overload resolution. The installed header preserves signed zero. Underflow may produce a subnormal or signed zero. Canonicalization discards the sign and payload of NaNs. Use the bit accessors to preserve them.

## Example

Round `0x1.003p0f` and `-0x1.003p0f` toward zero to FP16. The codes `0x3c00` and `0xbc00` represent 1 and −1.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void store_half(const float* src, asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto value = asc::numeric_convert<asc::float16,
        asc::rounding_mode::toward_zero>(src[i]);
    dst[i] = asc::to_bits(value);
}
```

## See also

[`is_numeric_conversion_supported_v`](is_numeric_conversion_supported_v.md) · [`rounding_mode`](rounding_mode.md) · [`saturation_mode`](saturation_mode.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
