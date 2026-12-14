# INT_MAX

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

`INT_MAX` is the inclusive upper bound of the integer type `int` on the target.

## Declaration

Use `INT_MAX` without parentheses. On 950PR the expression has type `int`.

## Constraints

Compare directly with `INT_MAX` when checking this bound. Keep signed arithmetic within the range of its result type.

## Example

### SIMT programming: Check 32-bit dimensions

Use a one-dimensional grid covering all `count` outputs, with one result per active thread. Prepare shape metadata for an operator with signed 32-bit dimensions. Convert a 64-bit unsigned length to `int` only if it is at most `INT_MAX`, otherwise write the error marker −1. `[0,2147483647,2147483648]` produces `[0,2147483647,-1]`.

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void narrow_shape_sizes(const unsigned long long* sizes, int* dims, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto length = sizes[i];
    dims[i] = length <= static_cast<unsigned long long>(INT_MAX) ? static_cast<int>(length) : -1;
}
```

## Related APIs

- [API list for this header](asc_std_climits.md)
