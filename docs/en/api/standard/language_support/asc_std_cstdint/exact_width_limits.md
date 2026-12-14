# Exact-width integer limit macros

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

Include `<asc/std/cstdint>`.

N is 8, 16, 32 or 64. These macros give the representable ranges of the exactly N-bit integer types.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INT8_MIN`, `INT8_MAX`, `UINT8_MAX`, `INT16_MIN`, `INT16_MAX`, `UINT16_MAX`, `INT32_MIN`, `INT32_MAX`, `UINT32_MAX`, `INT64_MIN`, `INT64_MAX`, `UINT64_MAX`

## Constraints

Each group provides the signed minimum, signed maximum and unsigned maximum. The unsigned minimum is zero and has no separate UINT…_MIN macro.

## Example

### SIMT programming: Choose a fixed-width storage field

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Choose the smallest signed fixed-width field that can store each input losslessly and record the width in bits. The `int64_t` input fits the final choice. `[-129,-128,127,128,32767,32768,INT32_MIN,INT64_MIN]` produces `[16,8,8,16,16,32,32,64]`. For unsigned fields, check for a nonnegative value and the corresponding `UINTN_MAX`.

```cpp
#include <asc/std/cstdint>

__global__ void pick_storage_width(const asc::std::int64_t* values, asc::std::uint8_t* widths, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto value = values[i];
    if (value >= INT8_MIN && value <= INT8_MAX) {
        widths[i] = 8;
    } else if (value >= INT16_MIN && value <= INT16_MAX) {
        widths[i] = 16;
    } else if (value >= INT32_MIN && value <= INT32_MAX) {
        widths[i] = 32;
    } else {
        widths[i] = 64;
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
