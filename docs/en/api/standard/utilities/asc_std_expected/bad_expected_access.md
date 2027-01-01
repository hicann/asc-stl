# asc::std::bad_expected_access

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

`bad_expected_access<Error>` owns an error. Its `error()` overloads return a reference matching the exception’s const qualification and value category.

Available from C++17 in hosted, host-only translation units with exceptions enabled and the system header `<exception>` available. Defining `asc_stl_lib_disable_exceptions` or enabling freestanding mode disables the interface. It is unavailable in mixed BiSheng translation units and in AI Core SIMD or SIMT code.

## Declaration

```cpp
namespace asc::std {
template <class Error> class bad_expected_access;
template <> class bad_expected_access<void> : public ::std::exception {
protected:
    bad_expected_access() noexcept;
    bad_expected_access(const bad_expected_access&);
    bad_expected_access(bad_expected_access&&);
    bad_expected_access& operator=(const bad_expected_access&);
    bad_expected_access& operator=(bad_expected_access&&);
    ~bad_expected_access() override;
public:
    const char* what() const noexcept override;
};
template <class Error> class bad_expected_access : public bad_expected_access<void> {
public:
    explicit bad_expected_access(Error error);
    const char* what() const noexcept override;
    Error& error() & noexcept;
    const Error& error() const& noexcept;
    Error&& error() && noexcept;
    const Error&& error() const&& noexcept;
};
}
```

## Constraints

The shared base `bad_expected_access<void>` derives from `std::exception`. Its constructors, assignments and destructor are protected. Catch it by const reference to handle any error type. The null-terminated text returned by `what()` is implementation-defined. A reference to the payload is valid only during the exception’s lifetime. The base class is independent of support for `expected<void, Error>`.

## Example

Inspect a typed error code and read the diagnostic through the common base.

```cpp
#include <asc/std/expected>

int main()
{
    const asc::std::expected<int, int> result(asc::std::unexpect, 37);
    try {
        return result.value();
    } catch (const asc::std::bad_expected_access<int>& error) {
        const asc::std::bad_expected_access<void>& base = error;
        return error.error() == 37 && base.what() != nullptr ? 0 : 1;
    }
}
```

## Related APIs

- [`expected::value`](expected_value.md)
- [`expected`](expected.md)
- [Header API list](asc_std_expected.md)
