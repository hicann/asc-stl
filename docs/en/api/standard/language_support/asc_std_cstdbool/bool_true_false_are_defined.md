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

### SIMT · Expand Boolean configuration into task enable bits

Each input is an integer from a C configuration record, where any nonzero value enables the task. Check the compatibility macro at compile time when present. The device uses `bool` in both C++ standards. Each thread writes one mask in a one-dimensional grid. `[0, 7, -1]` yields `[0, 1, 1]`.

```cpp
#include <asc/std/cstdbool>
#include <asc/std/cstddef>

__global__ void unpack_enable_flags(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
#if defined(__bool_true_false_are_defined)
    static_assert(__bool_true_false_are_defined == 1);
#endif
    const bool enabled = input[i] != 0;
    output[i] = enabled ? 1 : 0;
}
```

## Related APIs

- [API list for this header](asc_std_cstdbool.md)
