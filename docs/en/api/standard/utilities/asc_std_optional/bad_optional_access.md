# asc::std::bad_optional_access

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

Header `<asc/std/optional>`.

Reports a call to `value()` on an empty `optional<T>`.

Available from C++17 in hosted, host-only translation units with exceptions enabled and the system header `<optional>` available. Defining `asc_stl_lib_disable_exceptions` or enabling freestanding mode disables the interface. It is unavailable in mixed BiSheng translation units and in AI Core SIMD or SIMT code.

## Declaration

```cpp
namespace asc::std {
using ::std::bad_optional_access;
}
```

## Constraints

This is the host `std::bad_optional_access` type. Catch it directly or through `std::exception`. The text from `what()` is implementation-dependent.

## Example

Catch the failed read and verify that the option remains empty.

```cpp
#include <asc/std/optional>

int main()
{
    asc::std::optional<int> limit;
    try {
        return limit.value();
    } catch (const asc::std::bad_optional_access& error) {
        return error.what() != nullptr && !limit.has_value() ? 0 : 1;
    }
}
```

## Related APIs

- [`optional::value`](optional_value.md)
- [`optional`](optional.md)
- [Header API list](asc_std_optional.md)
