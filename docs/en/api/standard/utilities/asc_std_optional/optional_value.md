# asc::std::optional::value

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

Checks whether `optional<T>` contains a value before reading or modifying it.

Available from C++17 in hosted, host-only translation units with exceptions enabled and the system header `<optional>` available. Defining `asc_stl_lib_disable_exceptions` or enabling freestanding mode disables the interface. It is unavailable in mixed BiSheng translation units and in AI Core SIMD or SIMT code.

## Function Prototype

These declarations belong to `optional`.

```cpp
constexpr T& value() &;
constexpr const T& value() const&;
constexpr T&& value() &&;
constexpr const T&& value() const&&;
```

## Parameters

No parameters.

## Return Value

On success the returned reference preserves the const qualification and value category of the object.

## Constraints

Throws `asc::std::bad_optional_access` when empty. These overloads apply to value types. The borrowed `optional<T&>` specialization keeps its existing interface. Calling this member on an rvalue does not disengage it.

## Example

Update a batch size through a reference, then read it through a const object.

```cpp
#include <asc/std/optional>

int main()
{
    asc::std::optional<int> batch(8);
    batch.value() *= 2;
    const auto& config = batch;
    return config.value() == 16 ? 0 : 1;
}
```

## Related APIs

- [`optional`](optional.md)
- [`bad_optional_access`](bad_optional_access.md)
- [Header API list](asc_std_optional.md)
