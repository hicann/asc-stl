# asc::std::uintptr_t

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

`asc::std::uintptr_t` is an unsigned integer type capable of storing a converted `void*`. Converting it back yields a pointer equal to the original.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

```cpp
namespace asc::std {
using ::uintptr_t;
} // namespace asc::std
```

## Constraints

For an object pointer, convert to `void*` before the round trip. An integer address alone gives no information about whether an object can be accessed there.

## Example

### SIMT programming: Mark aligned addresses

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Mark 16-byte-aligned starting positions before a grouped load. Convert each valid `uint32_t` address to `uintptr_t` and test its remainder modulo 16 without reading the sample. Starting from a 16-byte-aligned buffer, the first eight flags are `[1,0,0,0,1,0,0,0]`. The caller must also check the remaining readable length.

```cpp
#include <asc/std/cstdint>

__global__ void mark_aligned_samples(const asc::std::uint32_t* samples, asc::std::uint8_t* aligned, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto address = reinterpret_cast<asc::std::uintptr_t>(samples + i);
    aligned[i] = (address % 16 == 0);
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
