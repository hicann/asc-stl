# asc::std::source_location::source_location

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

`asc::std::source_location::source_location` initializes a `source_location` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

```cpp
constexpr source_location() noexcept = default;
constexpr source_location(const source_location&) noexcept;
constexpr source_location(source_location&&) noexcept;
```

## Parameters

Default construction takes no arguments. The implicit copy constructor takes a const lvalue reference to a location. The implicit move constructor takes an rvalue reference. Both copy the name pointers and unsigned coordinates into the new object.

## Return Value

No return value.

## Constraints

The default object holds two empty strings and zero for both coordinates. Use current() to supply names and coordinates. Constructing the location allocates no storage for the strings.

## Example

The kernel writes 6 integer values to `out` in global memory. The default location has zero coordinates and two empty strings. Copy a named const location recording line 27 and column 3, then move from a named object. The resulting location retains the coordinates and the null pointers. Expected output: `[0, 0, 1, 27, 3, 1]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_source_location(__gm__ int* out)
{
    using Location = s::source_location;
    constexpr Location empty{};
    constexpr Location source = Location::current(nullptr, nullptr, 27, 3);
    Location copy(source);
    Location moved(static_cast<Location&&>(copy));
    out[0] = empty.line();
    out[1] = empty.column();
    out[2] = empty.file_name()[0] == '\0' && empty.function_name()[0] == '\0';
    out[3] = moved.line();
    out[4] = moved.column();
    out[5] = moved.file_name() == nullptr && moved.function_name() == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
