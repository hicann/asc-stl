# `asc::native_numeric_t`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. C++17 / C++20.

## Description

Name the native type with the same encoding as the wrapper. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class T>
using native_numeric_t = typename numeric_format_traits<T>::native_type;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `T` | An unqualified wrapper from the [format table](asc_numeric_types.md), without references. |

## Result

The alias selects the native column of the [format table](asc_numeric_types.md). `native_numeric_t<float16>` denotes `half`.

## Constraints

Requires `numeric_format_traits<T>::has_native_type` to be `true`. Pure Host has no mappings. `int4` has none on any target. `int4x2` is registered only for SIMD. The Host pass also parses kernel signatures. Use `half*` in the signature and form the device-dependent alias in the kernel body.

## Example

Serialize native FP16 values. An input NaN encoded as `0x7e15` retains that exact code.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void serialize_half(const half* src,
    asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::native_numeric_t<asc::float16> value = src[i];
    const auto x = asc::from_native_numeric<asc::float16>(value);
    dst[i] = asc::to_bits(x);
}
```

## See also

[`numeric_format_traits`](numeric_format_traits.md) · [`from_native_numeric`](from_native_numeric.md) · [`to_native_numeric`](to_native_numeric.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
