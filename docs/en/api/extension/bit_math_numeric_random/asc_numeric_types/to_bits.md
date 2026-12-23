# `asc::to_bits`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Read the entire unsigned storage code. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class T>
constexpr typename numeric_format_traits<T>::storage_type to_bits(T value) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `T` | An unqualified wrapper from the [format table](asc_numeric_types.md), without references. |
| `value` | An initialized wrapper passed by value. Its type determines `T`. |

## Result

Returns `asc::std::uint16_t` for FP16 and BF16 and `asc::std::uint8_t` otherwise. The upper nibble of `int4` is zero. `int4x2` returns both elements in one byte.

## Constraints

No rounding or sign extension occurs. Agree on a byte order when exchanging two-byte codes across platforms.

## Example

Store activations as BF16. Convert `1.5f` first, then write the code `0x3fc0`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void save_bf16(const float* src, asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::numeric_convert<asc::bfloat16>(src[i]);
    dst[i] = asc::to_bits(x);
}
```

## See also

[`from_bits`](from_bits.md) · [`unpack_element`](unpack_element.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
