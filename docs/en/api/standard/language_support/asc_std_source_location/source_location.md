# asc::std::source_location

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

`asc::std::source_location` holds the file, function, line, and column information of the call site.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Declaration

```cpp
namespace asc::std {
class source_location;
} // namespace asc::std
```

## Constraints

In a default-constructed location the names are empty strings and the line and column are zero. Use `current()` to record a call site. If the compiler cannot report the column, `column()` returns zero.

## Example

The kernel writes 3 integer values to `out` in global memory. A default-constructed location has line zero. current takes two name pointers and two unsigned integers. Passing two null pointers sets both names to null while 27 and 3 record the line and column. Copying the object preserves those coordinates. Expected output: `[0, 27, 3]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location(__gm__ int* out)
{
    using Location = s::source_location;
    constexpr Location empty{};
    constexpr auto site = Location::current(nullptr, nullptr, 27, 3);
    constexpr Location copy = site;
    out[0] = empty.line();
    out[1] = copy.line();
    out[2] = copy.column();
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
