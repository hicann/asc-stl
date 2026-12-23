# `asc::from_native_numeric`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. C++17 / C++20.

## Description

Read a native value into the matching wrapper without changing its bits. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class T>
T from_native_numeric(const native_numeric_t<T>& value) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `T` | Specify the destination wrapper, such as `asc::float16`. The nested alias does not deduce `T`. |
| `value` | Const reference to the corresponding native object. The input is unchanged. |

## Result

Returns `T` by value. Reading `half` gives `float16`. Use `numeric_convert<float>` to obtain a `float` for arithmetic.

## Constraints

Requires `numeric_format_traits<T>::has_native_type` to be `true`. Pure Host has no mappings. `int4` has none on any target. `int4x2` is registered only for SIMD.

## Example

Expand native `half` activations to `float`. Native code `0x3e00` produces `1.5f`.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void expand_half(const half* src, float* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::from_native_numeric<asc::float16>(src[i]);
    dst[i] = asc::numeric_convert<float>(x);
}
```

## See also

[`native_numeric_t`](native_numeric_t.md) · [`to_native_numeric`](to_native_numeric.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
