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

Run on one AI Core with space for three int values at out in global memory. The pointer to const int initially compares equal to nullptr. After it points to a local integer, comparing it with NULL yields false. Assigning NULL again restores the null state. The expected output is `[1, 0, 1]`.

```cpp
#include <asc/std/cstddef>

extern "C" __global__ __vector__ void example_cstddef_null(__gm__ int* out)
{
    const int value = 9;
    const int* p = NULL;
    out[0] = p == nullptr;
    p = &value;
    out[1] = p == NULL;
    p = NULL;
    out[2] = p == nullptr;
}
```

## Related APIs

- [The null pointer type nullptr_t](nullptr_t.md)
- [API list for this header](asc_std_cstddef.md)
