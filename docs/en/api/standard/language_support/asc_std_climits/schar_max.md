# SCHAR_MAX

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

`SCHAR_MAX` is the inclusive upper bound of the integer type `signed char` on the target.

## Declaration

Use `SCHAR_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `SCHAR_MAX` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Quantize positive peaks

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Quantize integer peaks to nonnegative int8 activations. The `peaks` input has already been scaled and rounded. Clamp it between zero and `SCHAR_MAX` before writing a `signed char` per element. `[-3,0,127,140]` produces `[0,0,127,127]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void quantize_positive_peaks(const int* peaks, signed char* quantized, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int clipped = asc::std::clamp(peaks[i], 0, int(SCHAR_MAX));
    quantized[i] = static_cast<signed char>(clipped);
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
