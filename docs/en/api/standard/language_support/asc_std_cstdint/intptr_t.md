# asc::std::intptr_t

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

`asc::std::intptr_t` is a signed integer type capable of storing a converted `void*`. Converting it back yields a pointer equal to the original.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

```cpp
namespace asc::std {
using ::intptr_t;
} // namespace asc::std
```

## Constraints

For an object pointer, convert to `void*` before the round trip. An integer address alone gives no information about whether an object can be accessed there.

## Example

### SIMT programming: Build and consume row-address descriptors

Use a one-dimensional grid covering `count` tasks, with one task per active thread. A segmented operator uses a signed integer descriptor slot to retain each row’s start address. Here each row contains two `int32_t` values. The first kernel builds `count` `intptr_t` descriptors from `2 × count` inputs. The second loads the first element through each descriptor. Launch both on the same stream in the same device address space and keep the input alive until the second kernel completes. Rows `[[3,8],[-2,5],[9,7],[0,4]]` produce `[3,-2,9,0]`.

```cpp
#include <asc/std/cstdint>

__global__ void pack_row_starts(const asc::std::int32_t* rows, asc::std::intptr_t* starts, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const void* first = rows + i * 2;
    starts[i] = reinterpret_cast<asc::std::intptr_t>(first);
}

__global__ void gather_row_heads(const asc::std::intptr_t* starts, asc::std::int32_t* heads, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        const void* first = reinterpret_cast<const void*>(starts[i]);
        heads[i] = *static_cast<const asc::std::int32_t*>(first);
    }
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
