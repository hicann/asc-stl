# __bool_true_false_are_defined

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

Include `<asc/std/cstdbool>`.

`__bool_true_false_are_defined` is a C++17 compatibility macro. `bool` has two values, `true` and `false`. Converting them to `int` gives 1 and 0, respectively. These language features are available in both C++17 and C++20.

## Declaration

When first defined in C++17, the macro expands to the integer constant 1. Use its name without parentheses.

```cpp
#define __bool_true_false_are_defined 1
```

## Constraints

In C++20 you can still include the header. It leaves the macro undefined unless there was a previous definition, which is preserved in either mode.

## Example

`out` points to global memory with space for 3 `int` values. The first slot receives the marker value, or zero if the marker is absent. The other two convert the bool value true and its logical negation to int, yielding 1 and 0. With no definition before inclusion, the C++20 output is `[0, 1, 0]`. The C++17 output is `[1, 1, 0]`.

```cpp
#include <asc/std/cstdbool>

extern "C" __global__ __vector__ void example_cstdbool_bool_true_false_are_defined(__gm__ int* out)
{
#if defined(__bool_true_false_are_defined)
    out[0] = __bool_true_false_are_defined;
#else
    out[0] = 0;
#endif
    const bool enabled = true;
    out[1] = static_cast<int>(enabled);
    out[2] = static_cast<int>(!enabled);
}
```

## Related APIs

- [API list for this header](asc_std_cstdbool.md)
