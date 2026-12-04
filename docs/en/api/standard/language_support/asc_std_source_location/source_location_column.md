# asc::std::source_location::column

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

`asc::std::source_location::column` returns the column of the source location.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

Member of: [`asc::std::source_location`](source_location.md).

```cpp
[[nodiscard]] constexpr uint_least32_t column() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `uint_least32_t` | Returns the column of the source location. |

## Constraints

A default-constructed location returns zero. Explicit values are preserved. If the column builtin is unavailable, automatic capture uses zero for the column.

## Example

The kernel writes 2 integer values to `out` in global memory. Record the same line, 17, with two unsigned columns. column() takes no arguments and returns the first column (1) or the unknown column (0). Explicit column values are independent of indentation. Expected output: `[1, 0]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_column(__gm__ int* out)
{
    constexpr auto at_start = s::source_location::current(nullptr, nullptr, 17, 1);
    constexpr auto unknown = s::source_location::current(nullptr, nullptr, 17, 0);
    out[0] = at_start.column();
    out[1] = unknown.column();
}
```

## Related APIs

- [`asc::std::source_location`](source_location.md)
- [API list for this header](asc_std_source_location.md)
