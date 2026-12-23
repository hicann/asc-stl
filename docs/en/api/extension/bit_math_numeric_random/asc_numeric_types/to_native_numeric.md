# `asc::to_native_numeric`

## Product support

Ascend 950PR / 950DT, BiSheng 15, `dav-3510`, SIMT and scalar SIMD code. C++17 / C++20.

## Description

Transfer wrapper bits into the corresponding native type. Include `<asc/numeric_types>`.

## Declaration

Declared in `namespace asc`. Attributes and template constraints are omitted.

```cpp
template<class T>
native_numeric_t<T> to_native_numeric(T value) noexcept;
```

## Parameters

| Name | Meaning |
| --- | --- |
| `T` | An unqualified wrapper from the [format table](asc_numeric_types.md), without references. |
| `value` | A wrapper passed by value, used to deduce `T`. |

## Result

Returns `native_numeric_t<T>` with all bits preserved, including negative zero and NaN payloads.

## Constraints

Requires `numeric_format_traits<T>::has_native_type` to be `true`. Pure Host has no mappings. `int4` has none on any target. `int4x2` is registered only for SIMD. Transfer individual values. Do not reinterpret an array of wrappers as an array of native objects.

## Example

Prepare a `half` array for the next native computation. Code `0x8000` stores negative zero.

Use a one-dimensional SIMT grid. `count` is the logical element count. Use separate input and output buffers.

```cpp
#include <asc/numeric_types>

__global__ void load_half(const asc::std::uint16_t* src, half* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto x = asc::from_bits<asc::float16>(src[i]);
    dst[i] = asc::to_native_numeric(x);
}
```

## See also

[`native_numeric_t`](native_numeric_t.md) · [`from_native_numeric`](from_native_numeric.md) · [`from_bits`](from_bits.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
