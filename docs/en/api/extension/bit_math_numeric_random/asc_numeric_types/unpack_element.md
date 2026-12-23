# `asc::unpack_element`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Extract one four-bit code from a packed byte. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class Packed>
constexpr asc::std::uint8_t unpack_element(Packed value, unsigned index) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `Packed` | Only `int4x2`, `float4_e2m1x2` or `float4_e1m2x2`. |
| `value` | The pair used to deduce `Packed`. |
| `index` | 0 selects the low nibble and 1 the high nibble. |

## Result

Returns a zero-extended `asc::std::uint8_t` from 0 to 15. The low nibble of `0x78` gives 8, which decodes as −8 in `int4`.

## Constraints

Only indices 0 and 1 are valid. Invalid constant expressions fail to compile. The installed header terminates on a runtime violation. The experimental header checks violations only with assertions enabled and then terminates.

## Example

Unpack using the original weight count. With `[0x78, 0x0f]` and `count = 3` the result is `[-8, 7, -1]`. The padding never becomes a weight.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void restore_weights(const asc::std::uint8_t* src, asc::std::int32_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = asc::from_bits<asc::int4x2>(src[i / 2]);
    const auto code = asc::unpack_element(pair, i % 2);
    dst[i] = asc::numeric_convert<asc::std::int32_t>(asc::from_bits<asc::int4>(code));
}
```

## See also

[`pack_elements`](pack_elements.md) · [`from_bits`](from_bits.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
