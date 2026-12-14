# asc::std::uint64_t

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

`asc::std::uint64_t` is an exactly 64-bit unsigned integer ranging from `0` to `18446744073709551615`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This type is imported from the platform stdint.h, preserving its width and signedness properties.

```cpp
namespace asc::std {
using ::uint64_t;
}
```

## Constraints

The platform must provide an integer type exactly 64 bits wide. The minimum-width alternative, `uint_least64_t`, may be wider.

## Example

### SIMT programming: Pack feature keys

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Read `2 × count` unsigned 32-bit values as `[batch,feature]` pairs. Widen the batch to `uint64_t` before shifting it into the high half of the sortable key. `[1,0]`, `[0,9]` and `[UINT32_MAX,UINT32_MAX]` produce `4294967296`, `9` and `UINT64_MAX`.

```cpp
#include <asc/std/cstdint>

__global__ void pack_feature_keys(const asc::std::uint32_t* id_pairs, asc::std::uint64_t* keys, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = id_pairs + 2 * i;
    keys[i] = (static_cast<asc::std::uint64_t>(pair[0]) << 32) | pair[1];
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
