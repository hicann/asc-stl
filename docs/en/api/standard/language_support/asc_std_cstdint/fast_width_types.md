# Fast integer types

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

Each pair contains a signed and an unsigned type with at least the indicated width. The implementation selects its fast types for integer operations. The name does not establish a timing advantage for an individual kernel.

## Declaration

These are type aliases. Qualify their names with asc::std:: in variable declarations and template arguments.

`asc::std::int_fast8_t`, `asc::std::uint_fast8_t`, `asc::std::int_fast16_t`, `asc::std::uint_fast16_t`, `asc::std::int_fast32_t`, `asc::std::uint_fast32_t`, `asc::std::int_fast64_t`, `asc::std::uint_fast64_t`

## Constraints

The suffix is a minimum-width requirement. Use intN_t or uintN_t when an exact storage width is required. Distinct aliases can refer to the same underlying integer type.

## Example

### SIMT programming: Compute local channel energy

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Compute the energy of each group of four int8 channels. Use `int_fast32_t` and `uint_fast32_t` locally, then store `uint32_t` to preserve the output tensor layout. The sum of squares is at most 65536. The input has `4 × count` entries. Groups `[-128,-128,-128,-128]` and `[0,1,-2,3]` produce `[65536,14]`.

```cpp
#include <asc/std/cstdint>

__global__ void energy_of_four(const asc::std::int8_t* channels, asc::std::uint32_t* energy, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::uint_fast32_t sum = 0;
    for (unsigned c = 0; c < 4; ++c) {
        const asc::std::int_fast32_t sample = channels[4 * i + c];
        sum += static_cast<asc::std::uint_fast32_t>(sample * sample);
    }
    energy[i] = static_cast<asc::std::uint32_t>(sum);
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
