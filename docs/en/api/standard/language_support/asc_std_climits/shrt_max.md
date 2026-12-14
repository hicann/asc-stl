# SHRT_MAX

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

`SHRT_MAX` is the inclusive upper bound of the integer type `short` on the target.

## Declaration

Use `SHRT_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `SHRT_MAX` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Apply gain to sensor samples

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Apply a gain of two to signed 16-bit samples. Multiply in `int`, then clamp to the range of `short` before writing the result. `[-100,0,16383,20000]` produces `[-200,0,32766,32767]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void saturate_sensor_gain(const short* samples, short* output, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int scaled = int(samples[i]) * 2;
    output[i] = static_cast<short>(asc::std::clamp(scaled, int(SHRT_MIN), int(SHRT_MAX)));
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
