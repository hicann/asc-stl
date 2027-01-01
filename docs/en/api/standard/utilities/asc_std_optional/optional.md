# asc::std::optional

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

Header: `<asc/std/optional>`.

`asc::std::optional` optionally holds a value.

Standard semantics reference: [cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional).

## Declaration

### Prototype 1

```cpp
namespace asc::std {
template<class T> class optional;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class T> class optional<T&>;
} // namespace asc::std
```

## Constraints

- For object types, copy construction requires a copy-constructible `T`. Copy assignment also requires a copy-assignable `T`. A trivial copy constructor is preserved. Assignment is trivial when construction, assignment, and destruction are all trivial. Copying `optional<T&>` copies the binding.
- The primary template requires a non-reference object type `T`. The reference specialization `optional<T&>` borrows its object.
- Host follows the valid C++17 operations.
- The operations that construction, assignment, invocation, and swap rely on must not throw on the device side.
- The reference specialization only allows safe same-type lvalue binding.
- Borrowed-pointer semantics are adopted; conversions that easily produce dangling references are not provided.

With exceptions enabled, host-only code can call [`value()`](optional_value.md) on a value-type `optional<T>`. Empty access throws [`bad_optional_access`](bad_optional_access.md). For references and device code, check `has_value()` before dereferencing.

## Example

### SIMT · Store an optional tile extent

A negative input means unspecified. Use eight in that case. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[4],[8]]`.

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    asc::std::optional<int> extent;
    if (raw >= 0) {
        extent.emplace(raw);
    }
    output[i] = extent.value_or(8);
}
```

## Related APIs

- [API list for this header](asc_std_optional.md)
