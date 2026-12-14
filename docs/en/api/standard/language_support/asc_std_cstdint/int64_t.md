# asc::std::int64_t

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

Header: `<asc/std/cstdint>`.

`asc::std::int64_t` is an exactly 64-bit signed integer ranging from `-9223372036854775808` to `9223372036854775807`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::int64_t;
}
```

## Constraints

The platform must provide an integer type exactly 64 bits wide. The minimum-width alternative, `int_least64_t`, may be wider.

## Example

### SIMT programming: Compute timestamp deltas

Use a one-dimensional grid covering `count` tasks, with one task per active thread. For each pair of unsigned 32-bit timestamps, subtract the reference time from the observation time. Widen first so negative deltas and positive deltas larger than a signed 32-bit value are representable. Pairs `[4294967295,0]`, `[0,4294967295]`, `[5,5]` produce `[-4294967295,4294967295,0]`.

```cpp
#include <asc/std/cstdint>

__global__ void timestamp_deltas(const asc::std::uint32_t* timestamp_pairs, asc::std::int64_t* delta, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = timestamp_pairs + 2 * i;
    delta[i] = static_cast<asc::std::int64_t>(pair[1]) - pair[0];
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
