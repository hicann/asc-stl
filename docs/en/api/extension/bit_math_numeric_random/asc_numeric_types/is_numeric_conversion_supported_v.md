# `asc::is_numeric_conversion_supported_v`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Check a source, destination and policy combination at compile time. Include `<asc/numeric_types>`.

The experimental `asc::pack_int4` and `asc::unpack_int4` convert between 64 INT32 lanes and 32 packed bytes on the AIV. Both use a B32 mask and clear inactive positions. `is_numeric_conversion_supported_v` covers scalar `numeric_convert` only. See [SIMD register examples and Ascend APIs](../../../../../../experimental/docs/en/numeric_types.md).

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class To, class From, rounding_mode R = rounding_mode::nearest_even,
         saturation_mode S = saturation_mode::none>
inline constexpr bool is_numeric_conversion_supported_v = /* implementation-defined */;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `To` | Destination value type, explicitly supplied. |
| `From` | Source type. Deduced from `value` for the function, explicit for the query. |
| `R` | [Rounding direction](rounding_mode.md), default `nearest_even`. |
| `S` | [Saturation policy](saturation_mode.md), default `none`. |

## Result

A compile-time Boolean. `<int4, asc::std::int32_t>` defaults to `false`. Supplying `nearest_even, finite` gives `true` in strict mode. The query neither inspects data nor implies a native mapping.

## Constraints

The experimental header supports scalar conversions on host and device. Check the [rounding and saturation matrix](numeric_convert.md) for the target.

Use unqualified value types without references and valid enumerators. Floating-point conversion requires IEEE binary32 and strict floating-point compilation. With `__FAST_MATH__` the installed header disables floating-point conversions. The experimental header also disables integer conversions.

## Example

Check the FP16 output path when compiling the kernel. An input of `1.5f` writes `0x3e00`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void convert_tile(const float* src, asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using out = asc::float16;
    static_assert(asc::is_numeric_conversion_supported_v<out, float>);
    dst[i] = asc::to_bits(asc::numeric_convert<out>(src[i]));
}
```

## See also

[`numeric_convert`](numeric_convert.md) · [`numeric_format_traits`](numeric_format_traits.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
