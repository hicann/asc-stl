# asc::std::toupper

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

Header: `<asc/std/cctype>`.

`asc::std::toupper` converts a lowercase letter to the corresponding uppercase letter; it returns the original value when no corresponding conversion exists.

Standard semantics reference: [cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype).

## Function Prototype

```cpp
namespace asc::std {
int toupper(int value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | An `int` holding an unsigned byte value or the end-of-input marker `EOF`. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Maps a–z to A–Z on device. Other inputs, including EOF, are unchanged. |

## Constraints

Pass an int holding EOF or a value representable as unsigned char. Convert a possibly signed char to unsigned char before promotion to int. Preserve EOF when it comes from an input function. Device code uses fixed C-locale rules. Host code delegates to its standard library.

## Example

### SIMT programming · canonicalize axis labels

A tensor descriptor stores axis labels in uppercase. Convert each incoming byte to uppercase and preserve separators. Cover `count` items with a one-dimensional grid. The input has `count` bytes. Use a separate output of `count` bytes.

```cpp
#include <asc/std/cctype>
#include <asc/std/cstddef>

__global__ void canonicalize_axis_names(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = static_cast<unsigned char>(asc::std::toupper(input[i]));
}
```

`"nCh,w"` → `"NCH,W"`.

### SIMD programming · extract a plane by its channel label

One image row contains three RGB planes of eight floats each. Launch one vector core. Its control code converts the requested ASCII label to uppercase and selects the plane for a 32-byte copy. Use separate, 32-byte-aligned buffers of 24 and eight floats.

```cpp
#include <asc/std/cctype>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_color_plane(__gm__ float* rgb, __gm__ float* out, unsigned char label)
{
    const int channel = asc::std::toupper(label);
    if (channel != 'R' && channel != 'G' && channel != 'B') {
        return;
    }
    asc_init();
    const unsigned plane = channel == 'R' ? 0 : (channel == 'G' ? 1 : 2);
    __ubuf__ float local[8];
    asc_copy_gm2ub(local, rgb + 8 * plane, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(out, local, sizeof(local));
    asc_sync();
}
```

Label `'g'` selects green. For input `0…23`, the result is `[8, 9, 10, 11, 12, 13, 14, 15]`. Unrecognized labels return before writing.

## Related APIs

- [API list for this header](asc_std_cctype.md)
