# asc::std::chars_format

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

Header: `<asc/std/charconv>`.

`asc::std::chars_format` is provided by `<asc/std/charconv>`; it is the [charconv.syn] format vocabulary bitmask enumeration, whose enumerator values are independent of the host standard library, and hosted and device compilation share the same representation

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Declaration

```cpp
enum class chars_format { scientific = 0x1, fixed = 0x2, hex = 0x4, general = fixed | scientific };
```

## Constraints

- The [charconv.syn] format vocabulary bitmask enumeration; the enumerator values are independent of the host standard library, and hosted and device compilation share the same representation.

## Example

### SIMT programming: Filter format tags for decimal fields

Each row supplies a 32-bit format tag. A decimal feature export accepts fixed, scientific and their combination, general. Each thread writes 1 for a nonempty tag containing only accepted bits. Tags `[1, 2, 3, 4, 5, 0]` give `[1, 1, 1, 0, 0, 0]`. This uses the enum’s bit operations. The current public header provides integer text conversion.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void accept_decimal_formats(const unsigned* tags, unsigned char* accepted, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto format = static_cast<asc::std::chars_format>(tags[i]);
    constexpr auto allowed = asc::std::chars_format::fixed | asc::std::chars_format::scientific;
    const auto empty = asc::std::chars_format{};
    accepted[i] = format != empty && (format & ~allowed) == empty;
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
