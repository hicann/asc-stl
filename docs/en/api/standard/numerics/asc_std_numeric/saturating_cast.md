# asc::std::saturating_cast

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/numeric>`.

`asc::std::saturating_cast` converts an integer to the target integer type; when the value is outside the representable range of the target type, it returns the corresponding minimum or maximum value.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

```cpp
namespace asc::std {
template<class U, class T> constexpr U saturating_cast(T value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `U` | The target integer type of the conversion. |
| `T` | The source integer type of the value to convert. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The integer value to convert; when the result is outside the representable range of the target type U, it is clamped to the boundaries of U. |

## Return Value

| Return type | Description |
| --- | --- |
| `U` | The integer result clamped to the boundaries of the target type. |

## Constraints

- The standard integer types `signed char`, `unsigned char`, `short`, `unsigned short`, `int`, `unsigned int`, `long`, `unsigned long`, `long long`, and `unsigned long long` can be used; `bool`, plain `char`, `wchar_t`, `char8_t`, `char16_t`, `char32_t`, and floating-point types are not accepted.
- Both the source type and the target type must satisfy the integer type requirements above; the conversion preserves the original value within the range of the target type.
- Can be called in Host, AI Core SIMD programming, and AI Core SIMT programming; the interface is `constexpr` and does not throw.

## Example

### SIMT · Pack filtered values into an 8-bit image

The filter produces int values and the destination image holds unsigned char pixels. One thread converts one element, saturating negative values to zero and values over 255 to 255. Input [-3, 0, 42, 255, 300] produces [0, 0, 42, 255, 255].

Launch a one-dimensional grid with at least `count` threads. Use separate input and output buffers.

```cpp
#include <asc/std/numeric>

__global__ void pack_pixels(const int* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::saturating_cast<unsigned char>(input[i]);
}
```

### SIMD · Fill image border rows with their quantized zero points

The input supplies one int zero point per row. Each vector core fills 32 unsigned 8-bit border pixels. The control code converts the zero point into [0, 255] with saturating_cast, and a vector function broadcasts the resulting byte over the row. Use a 32-byte-aligned output buffer. Zero points [-3, 127, 260] give three rows of 0, 127 and 255, respectively, each repeated 32 times.

Launch `count` vector cores and use separate input and output buffers.

```cpp
#include <asc/std/numeric>
#include "c_api/asc_simd.h"

__simd_vf__ inline void broadcast_pad(__ubuf__ unsigned char* dst, unsigned char pad)
{
    unsigned length = 32;
    vector_bool mask = asc_update_mask_b8(length);
    vector_uint8_t pixels;
    asc_duplicate_scalar(pixels, pad, mask);
    asc_storealign(dst, pixels, mask);
}

__global__ __vector__ void pad_with_zero_point(__gm__ int* input, __gm__ unsigned char* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const unsigned char pad = asc::std::saturating_cast<unsigned char>(input[row]);
    __ubuf__ unsigned char staging[32];
    broadcast_pad(staging, pad);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 32 * row, staging, sizeof(staging));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
