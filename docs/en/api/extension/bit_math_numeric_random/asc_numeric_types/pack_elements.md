# `asc::pack_elements`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Combine two four-bit codes into a byte. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class Packed>
constexpr Packed pack_elements(asc::std::uint8_t low, asc::std::uint8_t high) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `Packed` | Only `int4x2`, `float4_e2m1x2` or `float4_e1m2x2`. |
| `low` | Code for element 0 in bits 0 through 3. |
| `high` | Code for element 1 in bits 4 through 7. |

## Result

Returns `Packed` with code `low + 16 * high`. Both FP4 formats use this order and interpret the codes differently.

## Constraints

Both codes must be in [0, 15]. Convert negative weights to `int4` before extracting their codes. Invalid constant expressions fail to compile. The installed header terminates on a runtime violation. The experimental header checks violations only with assertions enabled and then terminates.

## Example

Assign one output byte to each of `count / 2 + count % 2` active threads. Allocate that many bytes. Pad the last high nibble with zero if needed. Saturating `[-9, 7, -1]` produces `[0x78, 0x0f]`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void pack_weights(const asc::std::int32_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count / 2 + count % 2) {
        return;
    }
    using r = asc::rounding_mode;
    using s = asc::saturation_mode;
    const auto j = 2 * i;
    const auto low = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(src[j]);
    const asc::std::int32_t next = j + 1 < count ? src[j + 1] : 0;
    const auto high = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(next);
    dst[i] = asc::to_bits(asc::pack_elements<asc::int4x2>(asc::to_bits(low), asc::to_bits(high)));
}
```

## See also

[`unpack_element`](unpack_element.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
