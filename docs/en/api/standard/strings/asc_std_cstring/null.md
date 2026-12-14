# NULL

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

`<asc/std/cstring>` exposes `NULL` through the headers it includes on the current toolchain. This null pointer constant can initialize a pointer, clear one, or test whether it is null.

## Declaration

`NULL` is an object-like macro with no arguments. Use the name directly. Its expansion is implementation-defined and can, for example, be an integer literal zero or `nullptr`.

## Constraints

Use the macro in a pointer context. When overloads take both integer and pointer parameters, an integral definition of `NULL` can affect overload resolution. The C++ keyword `nullptr` explicitly provides the null pointer type. Dereferencing a null pointer is invalid.

## Example

### SIMT programming: Handle an optional zero-point correction

Launch a one-dimensional grid covering `count` records, one record per active thread. `zero_point` is an optional read-only device pointer to one shared `int`. Use zero when it is `NULL`. The input and output each hold `count` entries and each sum must fit `int`. Samples `[2,8,-3]` with correction 7 produce `[9,15,4]`. With a null pointer they are copied unchanged.

```cpp
#include <asc/std/cstring>

__global__ void optional_zero_points(const int* samples, int* corrected, unsigned count, const int* zero_point)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int adjustment = zero_point == NULL ? 0 : *zero_point;
    corrected[i] = samples[i] + adjustment;
}
```

## Related APIs

- [API list for this header](asc_std_cstring.md)
