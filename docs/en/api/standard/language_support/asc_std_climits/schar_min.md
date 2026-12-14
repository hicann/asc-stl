# SCHAR_MIN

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

`SCHAR_MIN` is the inclusive lower bound of the integer type `signed char` on the target.

## Declaration

Use `SCHAR_MIN` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `SCHAR_MIN` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Decode confidence values

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Shift signed eight-bit confidence codes onto the range 0 through 255. Promote each code to `int` before subtracting `SCHAR_MIN`, so the lowest code maps to zero. `[-128,-127,0,127]` produces `[0,1,128,255]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void decode_confidence(const signed char* codes, int* confidence, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int score = codes[i];
    confidence[i] = score - int(SCHAR_MIN);
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
