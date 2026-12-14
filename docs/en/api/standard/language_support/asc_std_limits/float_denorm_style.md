# asc::std::float_denorm_style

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

Header: `<asc/std/limits>`.

`asc::std::float_denorm_style` lists the subnormal representation categories of floating-point types.

Standard semantics reference: [cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits).

## Declaration

```cpp
namespace asc::std {
enum float_denorm_style {
    denorm_indeterminate = -1, denorm_absent = 0, denorm_present = 1
};
}
```

## Constraints

- This is an unscoped enum with the complete set of enumerator definitions; the enumeration constants are in the asc::std namespace.
- numeric_limits reports the representation or rounding characteristics of the queried type; the enumeration values themselves do not change the hardware floating-point state.

## Example

### SIMT programming · flag subnormal weights in storage

The input contains IEEE 754 binary32 weight encodings read in native byte order, one 32-bit word per weight. Each thread checks one word. It uses `has_denorm` to verify the format supports subnormals, then checks for a zero exponent and a nonzero fraction. Both buffers have `count` entries. Launch a one-dimensional grid covering all entries.

```cpp
#include <asc/std/cstddef>
#include <asc/std/cstdint>
#include <asc/std/limits>

__global__ void flag_subnormal_weights(const asc::std::uint32_t* bits, unsigned* flags, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::float_denorm_style style = asc::std::numeric_limits<float>::has_denorm;
    static_assert(style == asc::std::denorm_present, "this kernel expects binary32 with subnormals");
    const auto magnitude = bits[i] & 0x7fffffffu;
    flags[i] = magnitude != 0 && magnitude < 0x00800000u;
}
```

The flags for `[0x00000000, 0x00000001, 0x807fffff, 0x00800000]` are `[0, 1, 1, 0]`. Removing the sign bit also recognizes negative subnormals. The check describes storage. Arithmetic instructions have their own rules for subnormal operands.

## Related APIs

- [API list for this header](asc_std_limits.md)
