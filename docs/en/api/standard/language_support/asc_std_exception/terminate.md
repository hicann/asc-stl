# asc::std::terminate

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

Header: `<asc/std/exception>`.

`asc::std::terminate` terminates the current execution and does not return. On the host it calls the installed termination handler. In a kernel it triggers a device fault.

Standard semantics reference: [cppreference `exception`](https://en.cppreference.com/w/cpp/header/exception).

## Function Prototype

```cpp
namespace asc::std {
[[noreturn]] void terminate() noexcept;
} // namespace asc::std
```

## Parameters

No parameters.

## Return Value

The return type is `void`. Once the function is entered, control never reaches the next statement in the caller.

## Constraints

- `[[noreturn]]` marks a call that never returns control to its caller. `noexcept` specifies that no C++ exception can propagate back to that caller.
- In AI Core SIMD and AI Core SIMT programming, terminates the current device execution. The specific status code of a device fault is not part of the interface guarantee.

## Example

Run on one AI Core with space for 1 int value at out in global memory. Initialize out[0] with an integer readiness flag. Any nonzero value means the data is ready, so the kernel writes 1. A zero calls the parameterless terminate() and ends device execution before the assignment. The zero-input path does not return normally. For a nonzero input, the expected output is `[1]`.

```cpp
#include <asc/std/exception>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_exception_terminate(__gm__ int* out)
{
    static_assert(noexcept(s::terminate()));
    if (out[0] == 0) {
        s::terminate();
    }
    out[0] = 1;
}
```

## Related APIs

- [API list for this header](asc_std_exception.md)
