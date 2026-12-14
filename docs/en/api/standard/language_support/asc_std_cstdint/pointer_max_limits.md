# Pointer integer and maximum-width integer limits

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

The INTPTR and UINTPTR macros give the limits of the integer types suitable for round-tripping a void pointer. INTMAX and UINTMAX give the limits of the implementation’s standard maximum-width integer types.

## Declaration

These are integral constant macros without arguments. Use the macro names directly. The corresponding integer types are in namespace asc::std.

`INTPTR_MIN`, `INTPTR_MAX`, `UINTPTR_MAX`, `INTMAX_MIN`, `INTMAX_MAX`, `UINTMAX_MAX`

## Constraints

An integer within the range need not represent a valid address. Recover an original pointer through a suitable round trip of that pointer value.

## Example

### SIMT programming: Check descriptor field widths

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Before converting descriptors, determine which integer fields can hold each nonnegative offset. Result bit 0 denotes `intptr_t` and bit 1 denotes `uintptr_t`. Input type `uintmax_t` covers both nonnegative maxima. On 950PR `[0,INTPTR_MAX,UINTPTR_MAX,UINTMAX_MAX]` produces `[3,3,2,2]`. These flags describe representability only; the code does not construct or dereference an address.

```cpp
#include <asc/std/cstdint>

__global__ void check_offset_fields(const asc::std::uintmax_t* offsets, asc::std::uint8_t* formats, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto offset = offsets[i];
    const unsigned signed_ok = offset <= static_cast<asc::std::uintmax_t>(INTPTR_MAX);
    const unsigned unsigned_ok = offset <= UINTPTR_MAX;
    formats[i] = static_cast<asc::std::uint8_t>(signed_ok | (unsigned_ok << 1));
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
