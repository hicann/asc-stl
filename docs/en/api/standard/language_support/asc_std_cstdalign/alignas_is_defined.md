# __alignas_is_defined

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

Include `<asc/std/cstdalign>`.

`__alignas_is_defined` is a C++17 compatibility macro. Use `alignas(16)` to request 16-byte alignment and `alignof(T)` to read the alignment of type `T` in bytes. These language features are available in both C++17 and C++20.

## Declaration

When first defined in C++17, the macro expands to the integer constant 1. Use its name without parentheses.

```cpp
#define __alignas_is_defined 1
```

## Constraints

In C++20 you can still include the header. It leaves the macro undefined unless there was a previous definition, which is preserved in either mode.

## Example

`out` points to global memory with space for 2 `int` values. The first slot receives the marker value, or zero if the marker is absent. The second uses `alignof` to read the alignment in bytes of `Record`, which was declared with `alignas(16)`. With no definition before inclusion, the C++20 output is `[0, 16]`. The C++17 output is `[1, 16]`.

```cpp
#include <asc/std/cstdalign>

extern "C" __global__ __vector__ void example_cstdalign_alignas_is_defined(__gm__ int* out)
{
#if defined(__alignas_is_defined)
    out[0] = __alignas_is_defined;
#else
    out[0] = 0;
#endif
    struct alignas(16) Record { int field; };
    out[1] = alignof(Record);
}
```

## Related APIs

- [API list for this header](asc_std_cstdalign.md)
