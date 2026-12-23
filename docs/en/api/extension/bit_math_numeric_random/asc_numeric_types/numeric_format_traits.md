# `asc::numeric_format_traits`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Look up a wrapper’s format, storage layout and native mapping. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class T> struct numeric_format_traits;
enum class numeric_format {
    fp16 = 0, bf16 = 1, fp8_e4m3fn = 2, fp8_e5m2 = 3, fp8_e8m0 = 4,
    hif8 = 5, fp4_e2m1x2 = 6, fp4_e1m2x2 = 7, int4x2 = 8, int4 = 9
};
```

## Parameters

| Name | Meaning |
| --- | --- |
| `T` | An unqualified wrapper from the [format table](asc_numeric_types.md), without references. |
| `format` | The `numeric_format` enumerator that identifies the encoding. |
| `storage_type` | Unsigned type holding all bits of one object. |
| `bits` | Width of one logical element in bits. |
| `storage_bits` | Total bits per stored object. |
| `lanes` | Logical elements per object, 1 for scalars and 2 for pairs. |
| `has_native_type` | Whether the current compilation target provides a native mapping. |
| `native_type` | Present only when the mapping exists. |

## Result

Members are available at compile time. `bits / storage_bits / lanes` are `4 / 8 / 1` for `int4` and `4 / 8 / 2` for `int4x2`.

## Constraints

The experimental header adds scalar `fp4_e2m1 = 10` and `fp4_e1m2 = 11`. Packed pairs support bit packing. See the [conversion matrix](numeric_convert.md).

## Example

Use `lanes` to compute the byte and lane for each logical index. With `[0x72, 0x06]` and `count = 3` the E2M1 codes are `[2, 7, 6]`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void split_fp4(const asc::std::uint8_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using pair = asc::float4_e2m1x2;
    constexpr unsigned lanes = asc::numeric_format_traits<pair>::lanes;
    const auto packed = asc::from_bits<pair>(src[i / lanes]);
    dst[i] = asc::unpack_element(packed, i % lanes);
}
```

## See also

[`native_numeric_t`](native_numeric_t.md) · [`is_numeric_conversion_supported_v`](is_numeric_conversion_supported_v.md) · [`unpack_element`](unpack_element.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
