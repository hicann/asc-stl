# Minimum-width integer types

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

Each pair contains one signed and one unsigned integer type with at least the indicated width. A least type uses the smallest available integer storage that satisfies its width requirement.

## Declaration

These are type aliases. Qualify their names with asc::std:: in variable declarations and template arguments.

`asc::std::int_least8_t`, `asc::std::uint_least8_t`, `asc::std::int_least16_t`, `asc::std::uint_least16_t`, `asc::std::int_least32_t`, `asc::std::uint_least32_t`, `asc::std::int_least64_t`, `asc::std::uint_least64_t`

## Constraints

The suffix is a minimum-width requirement. Use intN_t or uintN_t when an exact storage width is required. Distinct aliases can refer to the same underlying integer type.

## Example

### SIMT programming: Count a tile’s active prefix

Use a one-dimensional grid covering `count` tasks, with one task per active thread. For each 300-pixel mask row, count consecutive active pixels from its start. A count can exceed 255, so choose the smallest unsigned integer type with at least 16 bits. The input has `300 × count` entries. Allocate `count` output elements using the target `sizeof(asc::std::uint_least16_t)`. A fully active row, a row with two leading active entries and a row starting with zero produce `[300,2,0]`.

```cpp
#include <asc/std/cstdint>

__global__ void run_lengths(const asc::std::uint8_t* active, asc::std::uint_least16_t* lengths, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr unsigned width = 300;
    const auto first = active + width * i;
    asc::std::uint_least16_t run = 0;
    while (run < width && first[run] != 0) {
        ++run;
    }
    lengths[i] = run;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
