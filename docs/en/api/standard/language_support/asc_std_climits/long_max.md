# LONG_MAX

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

Include `<asc/std/climits>`.

`LONG_MAX` is the inclusive upper bound of the integer type `long` on the target.

## Declaration

Use `LONG_MAX` without parentheses. On 950PR the expression has type `long`.

## Constraints

Compare directly with `LONG_MAX` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Convert to signed offsets

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Some indexing interfaces accept `long` and reserve −1 for invalid entries. Compare each unsigned byte offset with `LONG_MAX` before converting. `[0,LONG_MAX,ULONG_MAX]` produces `[0,LONG_MAX,-1]`. `long` is 64-bit on the 950PR LP64 target.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void fit_signed_offsets(const unsigned long* byte_offsets, long* signed_offsets, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto byte = byte_offsets[i];
    signed_offsets[i] = byte <= static_cast<unsigned long>(LONG_MAX) ? static_cast<long>(byte) : -1L;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
