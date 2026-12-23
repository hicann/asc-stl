# `<asc/numeric_types>`: low-precision numeric formats

## Product support

C++17 / C++20. Host code requires no CANN installation. Device code targets Ascend 950PR / 950DT with BiSheng 15 and `dav-3510`. Native interoperation requires a device mapping.

## Description

The experimental header converts eight low-precision floating-point scalars to and from `float` on the host and in Ascend 950 SIMT and SIMD scalar code. Place `experimental/include` before `include`. Use C++17 or C++20 with strict floating point and target `dav-3510` for kernels.

Choose an operation by the input representation. Read FP16 code `0x3e00` with `from_bits<float16>`, round the value `1.5f` with `numeric_convert<float16>` or import a native `half` with `from_native_numeric<float16>`. All three can produce the same wrapper.

| API | Purpose |
| --- | --- |
| [`asc::numeric_format_traits`](numeric_format_traits.md) | Look up a wrapper’s format, storage layout and native mapping |
| [`asc::from_bits`](from_bits.md) | Build a wrapper from an existing encoding |
| [`asc::to_bits`](to_bits.md) | Read the entire unsigned storage code |
| [`asc::pack_elements`](pack_elements.md) | Combine two four-bit codes into a byte |
| [`asc::unpack_element`](unpack_element.md) | Extract one four-bit code from a packed byte |
| [`asc::is_numeric_conversion_supported_v`](is_numeric_conversion_supported_v.md) | Check a source, destination and policy combination at compile time |
| [`asc::numeric_convert`](numeric_convert.md) | Convert one scalar under explicit policies |
| [`asc::pack_int4(values, active)`](../../../../../../experimental/docs/en/numeric_types.md) | Experimental AIV conversion of 64 INT32 lanes to 32 bytes with saturation to [−8, 7], low nibble first |
| [`asc::unpack_int4(packed, active)`](../../../../../../experimental/docs/en/numeric_types.md) | Experimental AIV sign extension of 64 INT4 values from 32 bytes to INT32 |
| [`asc::rounding_mode`](rounding_mode.md) | Select how to round when narrowing floating-point values |
| [`asc::saturation_mode`](saturation_mode.md) | Choose how to handle overflow and infinity |
| [`asc::native_numeric_t`](native_numeric_t.md) | Name the native type with the same encoding as the wrapper |
| [`asc::to_native_numeric`](to_native_numeric.md) | Transfer wrapper bits into the corresponding native type |
| [`asc::from_native_numeric`](from_native_numeric.md) | Read a native value into the matching wrapper without changing its bits |

## Types and representations

The table omits `asc::` on wrappers and `asc::numeric_format::` on enumerators. The three numbers give bits per element, bits per object and elements per object. Native names follow the compiler types in this header.

| Wrapper | `format` | `bits/storage_bits/lanes` | Native type | Encoding |
| --- | --- | --- | --- | --- |
| `float16` | `fp16` | 16/16/1 | `half` | binary16, 1/5/10, bias 15 |
| `bfloat16` | `bf16` | 16/16/1 | `bfloat16_t` | BF16, 1/8/7, bias 127 |
| `float8_e4m3fn` | `fp8_e4m3fn` | 8/8/1 | `float8_e4m3_t` | Maximum finite value 448, NaN, no infinity |
| `float8_e5m2` | `fp8_e5m2` | 8/8/1 | `float8_e5m2_t` | Maximum finite value 57344, infinity and NaN |
| `float8_e8m0` | `fp8_e8m0` | 8/8/1 | `float8_e8m0_t` | Codes 0 through 254 mean `2^(code-127)`, 255 means NaN |
| `hifloat8` | `hif8` | 8/8/1 | `hifloat8_t` | The D field selects exponent and fraction widths |
| `float4_e2m1x2` | `fp4_e2m1x2` | 4/8/2 | `float4_e2m1x2_t` | Two E2M1 codes, magnitudes 0, 0.5, 1, 1.5, 2, 3, 4, 6 |
| `float4_e1m2x2` | `fp4_e1m2x2` | 4/8/2 | `float4_e1m2x2_t` | Two E1M2 codes, magnitudes 0 through 1.75 in steps of 0.25 |
| `int4x2` | `int4x2` | 4/8/2 | `int4x2_t` | Two four-bit two’s complement codes, SIMD native mapping only |
| `int4` | `int4` | 4/8/1 | — | Four-bit two’s complement in [−8, 7], upper nibble zero |
| `float4_e2m1` | `fp4_e2m1` | 4/8/1 | — | Experimental scalar |
| `float4_e1m2` | `fp4_e1m2` | 4/8/1 | — | Experimental scalar |

FP16 and BF16 have size and alignment 2 bytes. All others use 1 byte. All wrappers have trivial default construction and standard layout. Write a local `T x;` before reading it. `T{}` clears the encoding. `float8_e8m0{}` represents `2^-127` because E8M0 has no numerical zero. Assignment and copying preserve bits.

## Comparison with the standard layer

| Task | `asc::std` | `asc` |
| --- | --- | --- |
| Inspect bits | `bit_cast` copies representations between equally sized, trivially copyable objects. | `from_bits<int4>` requires a code in [0, 15]. `pack_elements` fixes the order of the nibbles. |
| Bound a value | `saturating_cast` uses the limits of an ordinary destination integer. | `int4` occupies a byte yet represents [−8, 7]. Experimental host and device code code can also choose FP16 and BF16 rounding directions. |
| Select a path | `is_integral`, `is_floating_point` and `is_arithmetic` are false for the wrappers. | Query format, native mapping and conversion support separately. |

## Ascend interfaces and implementation

The examples use [SIMT built-in variables](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_variables.html) to assign work. Scalar functions do not launch threads or transfer tiles.

| Operation | Header implementation |
| --- | --- |
| [Bit access and packing](../../../../../../include/asc/__numeric_types/bits.h) | Store unsigned codes and use shifts and masks to pack and unpack nibbles. |
| [Installed conversion](../../../../../../include/asc/__numeric_types/conversion.h) | Extract sign, exponent and significand. Apply integer operations for rounding, saturation or sign extension. |
| [Experimental scalar conversion](../../../../../../experimental/include/asc/__numeric_types/conversion.h) | Pure SIMT FP16 and BF16 use SDK operations. Other formats use software conversions. |
| [Experimental register conversion](../../../../../../experimental/include/asc/__numeric_types/vector_int4.h) | After [`asc_int322int16_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int322int16.html), prefer [`asc_int162int4x2_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int4x2.html) or use [`asc_int162half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162half.html) and [`asc_half2int4x2_rn_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2int4x2.html) if the overload is unavailable. Unpack with [`asc_int4x22int16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int4x22int16.html) and [`asc_int162int32`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int32.html). |
| [Native interoperation](../../../../../../include/asc/__numeric_types/native.h) | Copy matching representations with `asc::std::bit_cast`. The compatibility path accesses the public byte of `int4x2_t`. |

## Constraints

Four-bit inputs to `from_bits<int4>` and `pack_elements` must lie in [0, 15]. `unpack_element` takes only index 0 or 1. Both headers reject invalid constant expressions. Runtime violations call `asc::std::terminate` in the installed header. The experimental header disables checks by default and violations then have undefined behavior.

Use ordinary pointers in SIMT. For scalar SIMD calls, load the GM or UB encoding into a local scalar before conversion and writeback. Register calls require strict floating-point mode and a B32 mask. Inactive elements are zero. Avoid pointer casts between wrapper and native arrays. `asc_stl_lib_has_numeric_types` indicates header availability. Check individual conversions for the current target and compiler flags.

## Example

Prepare weights on the Host. Saturation yields `[-8, 7, -1]` and packing gives two bytes `[0x78, 0x0f]`. The device [packing](pack_elements.md) and [unpacking](unpack_element.md) kernels use this layout.

```cpp
#include <asc/numeric_types>

int main()
{
    using r = asc::rounding_mode;
    using s = asc::saturation_mode;
    const asc::std::int32_t src[] = {-9, 7, -1};
    constexpr unsigned count = sizeof(src) / sizeof(src[0]);
    asc::std::uint8_t dst[count / 2 + count % 2]{};
    for (unsigned i = 0; i < count; i += 2) {
        const auto lo = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(src[i]);
        const asc::std::int32_t next = i + 1 < count ? src[i + 1] : 0;
        const auto hi = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(next);
        dst[i / 2] = asc::to_bits(asc::pack_elements<asc::int4x2>(asc::to_bits(lo), asc::to_bits(hi)));
    }
    return dst[0] == 0x78 && dst[1] == 0x0f ? 0 : 1;
}
```

## Related APIs

[Experimental header and kernels](../../../../../../experimental/docs/en/numeric_types.md) · [`<asc/type_traits>`](../../type_traits_and_utilities/asc_type_traits/asc_type_traits.md) · [`<asc/numeric>`](../asc_numeric/asc_numeric.md)

[Issue #85](https://gitcode.com/cann/asc-stl/issues/85) · [SIMD](https://asc.gitcode.com/api/SIMD-API/basic_api/data_structures/builtin_data_types.html) · [SIMT](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_data_types.html) · [OCP MX v1.0](https://www.opencompute.org/documents/ocp-microscaling-formats-mx-v1-0-spec-final-pdf)
