# asc::std::expected::value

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

Header `<asc/std/expected>`.

Accesses the success value of `expected<Value, Error>`. On failure the exception carries the stored error.

Available from C++17 in hosted, host-only translation units with exceptions enabled and the system header `<exception>` available. Defining `asc_stl_lib_disable_exceptions` or enabling freestanding mode disables the interface. It is unavailable in mixed BiSheng translation units and in AI Core SIMD or SIMT code.

## Function Prototype

These declarations belong to `expected`.

```cpp
constexpr Value& value() &;
constexpr const Value& value() const&;
constexpr Value&& value() &&;
constexpr const Value&& value() const&&;
```

## Parameters

No parameters.

## Return Value

On success the returned reference preserves the const qualification and value category of the object.

## Constraints

Requires a non-void `Value` and a copy-constructible `Error`. A move-only error type prevents calling `value()` even on a successful result. Lvalues copy the error into `bad_expected_access<Error>`. Rvalue overloads also require construction from `Error&&` or `const Error&&` as appropriate. Moving can change the stored error. Exceptions from error construction propagate.

## Example

Update a successful result and check the error code carried by a failed result.

```cpp
#include <asc/std/expected>

int main()
{
    using Size = asc::std::expected<int, int>;
    Size width(16);
    width.value() += 8;
    const Size invalid(asc::std::unexpect, -3);
    try {
        return invalid.value();
    } catch (const asc::std::bad_expected_access<int>& error) {
        return width.value() == 24 && error.error() == -3 ? 0 : 1;
    }
}
```

## Related APIs

- [`expected`](expected.md)
- [`bad_expected_access`](bad_expected_access.md)
- [Header API list](asc_std_expected.md)
