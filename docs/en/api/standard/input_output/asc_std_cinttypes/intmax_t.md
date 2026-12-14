# asc::std::intmax_t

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

Include `<asc/std/cinttypes>` or `<asc/std/cstdint>`.

`asc::std::intmax_t` can represent every value of every standard signed integer type on the target. On 950PR its underlying type is `long`.

## Declaration

The target compiler provides the underlying integer type.

```cpp
namespace asc::std {
using intmax_t = __INTMAX_TYPE__;
}
```

## Constraints

intmax_t is signed. Avoid arithmetic whose result cannot be represented in that type.

## Example

### SIMT programming: build indices for a padded sample

For a one-dimensional signal, apply a signed offset to each sample index and mark out-of-range positions with −1 for downstream padding. Each thread handles one sample. Converting the unsigned index to `asc::std::intmax_t` before adding its signed 32-bit offset preserves negative positions. The `offsets` and `source` buffers each hold `count` elements. Use a one-dimensional grid that covers all samples.

For `count = 4` and `offsets = [-1, -1, 1, 1]`, the shifted positions are `[-1, 0, 3, 4]` and the output is `[-1, 0, 3, -1]`.

```cpp
#include <asc/std/cinttypes>

__global__ void shift_sample_indices(const int* offsets, asc::std::intmax_t* source, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::intmax_t shifted = static_cast<asc::std::intmax_t>(i) + offsets[i];
    source[i] = (shifted >= 0 && shifted < count) ? shifted : -1;
}
```

## Related APIs

- [API list for this header](asc_std_cinttypes.md)
