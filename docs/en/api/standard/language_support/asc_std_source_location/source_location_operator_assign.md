# asc::std::source_location::operator=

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

Assignment replaces the destination’s file and function name pointers, line, and column with those from another location.

## Function Prototype

```cpp
constexpr source_location& operator=(const source_location&) noexcept;
constexpr source_location& operator=(source_location&&) noexcept;
```

## Parameters

The implicit copy assignment operator takes a const lvalue reference. The implicit move assignment operator takes an rvalue reference.

## Return Value

Both operators return a `source_location&` referring to the destination.

## Constraints

The destination must be mutable. Assignment copies the pointer values. Caller-supplied strings must still be valid when they are read.

## Example

The kernel writes 6 integer values to `out` in global memory. Copy from a named const source, then move-assign from a temporary holding a different position. Each assignment returns a reference to the destination. Expected output: `[1, 27, 3, 1, 41, 2]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_operator_assign(__gm__ int* out)
{
    using Location = s::source_location;
    const Location source = Location::current(nullptr, nullptr, 27, 3);
    Location target{};
    Location& first = (target = source);
    out[0] = &first == &target;
    out[1] = target.line();
    out[2] = target.column();
    Location& second = (target = Location::current(nullptr, nullptr, 41, 2));
    out[3] = &second == &target;
    out[4] = target.line();
    out[5] = target.column();
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
