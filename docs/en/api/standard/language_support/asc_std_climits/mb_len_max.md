# MB_LEN_MAX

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

`MB_LEN_MAX` is an integral constant giving the largest possible number of bytes in one multibyte character across the locales supported by the implementation. It can be used as an array bound.

## Declaration

Use `MB_LEN_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

A string terminator takes one additional byte.

## Example

### SIMT programming: Check encoded character lengths

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. In text preprocessing, each encoded character occupies a fixed-capacity slot of `MB_LEN_MAX` bytes. Check its runtime byte length before packing. Zero means no character. The mask describes capacity; the upstream encoder validates the encoding. With the 16-byte limit on 950PR, lengths `[0,1,4,16,17]` produce `[0,1,1,1,0]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void mark_storable_symbols(const unsigned* encoded_lengths, unsigned* fits, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned length = encoded_lengths[i];
    fits[i] = length != 0 && length <= MB_LEN_MAX;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
