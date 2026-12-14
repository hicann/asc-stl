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

`<asc/std/cstddef>` exposes `NULL` through the platform’s `<stddef.h>`. This null pointer constant can initialize a pointer, clear one, or test whether it is null.

## Declaration

`NULL` is an object-like macro with no arguments. Use the name directly. Its expansion is implementation-defined and can, for example, be an integer literal zero or `nullptr`.

## Constraints

Use the macro in a pointer context. When overloads take both integer and pointer parameters, an integral definition of `NULL` can affect overload resolution. The C++ keyword `nullptr` explicitly provides the null pointer type. Dereferencing a null pointer is invalid.

## Example

### SIMT programming: Apply an optional bias tensor

One thread handles one element. When present, `bias` points to an integer array as long as the input and is added elementwise. With a null pointer the kernel tests against `NULL` and copies the input. Input `[2, 5, 8]` with bias `[1, −2, 3]` gives `[3, 3, 11]`; omitting the bias gives `[2, 5, 8]`. The sum must fit in an int.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__global__ void apply_optional_bias(const int* input, const int* bias, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = bias == NULL ? input[i] : input[i] + bias[i];
}
```

## Related APIs

- [The null pointer type nullptr_t](nullptr_t.md)
- [API list for this header](asc_std_cstddef.md)
