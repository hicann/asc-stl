# asc::std::expected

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

Header: `<asc/std/expected>`.

`asc::std::expected` holds one active state between a success value and an error value.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Declaration

```cpp
namespace asc::std {
template<class Value, class Error> class expected;
} // namespace asc::std
```

## Constraints

- Copy construction requires both the value and error types to be copy-constructible. Copy assignment also requires both to be copy-assignable and at least one to be nothrow move-constructible. The copy constructor is trivial when both copy constructors are trivial. If both types also have trivial copy assignment and destruction, an available copy assignment is trivial.
- T must be a non-void type, and E must be an object type.
- Device operations must not throw. Host-only builds with exceptions provide [`value()`](expected_value.md). On failure, [`bad_expected_access<Error>`](bad_expected_access.md) carries the error.
- Provides construction, assignment, emplace, and swap.

## Example

### SIMT · Publish an extent or validation failure

Nonnegative extents are valid. Preserve error 2 on a failure and negate it in the output to distinguish errors. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[4],[-2]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    output[i] = extent ? *extent : -static_cast<int>(extent.error());
}
```

## Related APIs

- [API list for this header](asc_std_expected.md)
