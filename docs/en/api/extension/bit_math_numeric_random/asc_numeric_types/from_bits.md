# `asc::from_bits`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Build a wrapper from an existing encoding. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class T>
constexpr T from_bits(typename numeric_format_traits<T>::storage_type bits) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `T` | An unqualified wrapper from the [format table](asc_numeric_types.md), without references. |
| `bits` | Use `asc::std::uint16_t` for FP16 and BF16 and `asc::std::uint8_t` otherwise. Supply the whole byte for a pair. |

## Result

Returns `T` with the original bits, including the sign and payload of a NaN. `from_bits<float16>(1)` gives the smallest positive subnormal. The encoding of one is `0x3c00`.

## Constraints

`int4` accepts 0 through 15. Check wider integers before narrowing because the function cannot see discarded high bits. Invalid constant expressions fail to compile. The installed header terminates on a runtime violation. The experimental header checks violations only with assertions enabled and then terminates. Both experimental scalar FP4 formats also require codes in [0, 15].

## Example

Read stored FP16 codes and scale in `float`. With `scale = 2`, input `0x3e00` produces `3.0f`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void rescale_fp16(const asc::std::uint16_t* src, float* dst, float scale, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::from_bits<asc::float16>(src[i]);
    dst[i] = asc::numeric_convert<float>(x) * scale;
}
```

## See also

[`to_bits`](to_bits.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
