# `asc::saturation_mode`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. Host code also works without CANN. C++17 / C++20.

## Description

Choose how to handle overflow and infinity. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
enum class saturation_mode { none = 0, finite = 1 };
```

## Parameters

| Name | Meaning |
| --- | --- |
| `none` | Default. Overflow follows the destination format. |
| `finite` | Required for INT4 narrowing. The experimental header also accepts FP8, HiFloat8 and FP4 targets. |

## Result

For example, −9, 0 and 9 become INT4 −8, 0 and 7. Experimental decoding accepts the defaults only.

The installed floating-point `finite` policy clamps overflow and infinity to the signed finite limit. With `none`, E4M3FN maps source infinity and overflow after rounding to canonical NaN. Other formats map finite overflow to infinity or the signed finite limit according to rounding direction.

## Constraints

See [conversion policies](numeric_convert.md) for special values. Use bit access to preserve NaN payloads.

## Example

Clamp weights `[-9, 0, 9]` to INT4. Store one byte per element, yielding `[0x08, 0x00, 0x07]`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void clamp_weights(const asc::std::int32_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto q = asc::numeric_convert<asc::int4,
        asc::rounding_mode::nearest_even, asc::saturation_mode::finite>(src[i]);
    dst[i] = asc::to_bits(q);
}
```

## See also

[`rounding_mode`](rounding_mode.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
