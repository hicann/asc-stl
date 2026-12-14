# asc::std::expected::`operator*`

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

`asc::std::expected::operator*` dereferences the current iterator or value-holding object.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Function Prototype

The following is the declaration inside class `expected<Value, Error>`; Value and Error are the owning class template parameters.

```cpp
constexpr Value& operator*() & noexcept;
```

```cpp
constexpr const Value& operator*() const& noexcept;
```

```cpp
constexpr Value&& operator*() && noexcept;
```

```cpp
constexpr const Value&& operator*() const&& noexcept;
```

## Parameters

No function parameters. Value and Error are the parameters of the owning expected class template.

## Return Value

Returns Value&, const Value&, Value&&, or const Value&&. Returns a reference to the active success value, with cv/ref determined by this object; access requires has_value().

## Constraints

- The owning expected<Value, Error> requires a valid non-void value type and an error object type; the current operation must also satisfy the prototype, parameter, and state requirements on this page. Dereferencing requires has_value(); the resulting reference depends on the lifetime of the object and the current active value.

## Example

### SIMT · Read an end position from a valid result

Dereference only on success and add the extent to base offset eight. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[8],[12],[-1]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_operator_dereference(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    output[i] = extent.has_value() ? 8 + *extent : -1;
}
```

## Related APIs

- [`asc::std::expected`](expected.md)
- [API list for this header](asc_std_expected.md)
