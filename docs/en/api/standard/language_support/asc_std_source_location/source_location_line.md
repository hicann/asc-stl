# asc::std::source_location::line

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

Header: `<asc/std/source_location>`.

`asc::std::source_location::line` returns the line of the source location.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

Member of: [`asc::std::source_location`](source_location.md).

```cpp
[[nodiscard]] constexpr uint_least32_t line() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `uint_least32_t` | Returns the line of the source location. |

## Constraints

A default-constructed location returns zero. The third argument to `current` sets the line number. If omitted, a compiler with a line-number builtin records the line of the call.

## Example

The kernel writes 2 integer values to `out` in global memory. line() takes no arguments and returns an unsigned line number with at least 32 value bits. The first comparison tracks the call even if the example moves. The second checks that an explicit zero line is preserved. Expected output: `[1, 0]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_line(__gm__ int* out)
{
    constexpr unsigned expected = __LINE__ + 1;
    constexpr auto captured = s::source_location::current();
    constexpr auto zero = s::source_location::current(nullptr, nullptr, 0);
    out[0] = captured.line() == expected;
    out[1] = zero.line();
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
