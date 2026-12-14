# PTRDIFF_MAX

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

`PTRDIFF_MAX` is an integer constant expression for the maximum representable value of `ptrdiff_t`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

`<asc/std/cstdint>` obtains `PTRDIFF_MAX` from the platform `<stdint.h>` header.

## Constraints

Pointer subtraction counts array elements. Even for pointers into the same array, the difference must fit between `PTRDIFF_MIN` and `PTRDIFF_MAX`.

## Example

### SIMT programming: Check element distances

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Convert nonnegative element-distance metadata to `ptrdiff_t` for a subsequent range algorithm. Distances above `PTRDIFF_MAX` produce −1. On 950PR, `[0,PTRDIFF_MAX,UINT64_MAX]` produces `[0,PTRDIFF_MAX,-1]` without subtracting any pointers.

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

__global__ void check_element_distances(const asc::std::uint64_t* distances, asc::std::ptrdiff_t* signed_distances, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto distance = distances[i];
    signed_distances[i] = distance <= static_cast<asc::std::uintmax_t>(PTRDIFF_MAX)
                        ? static_cast<asc::std::ptrdiff_t>(distance) : -1;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
