# asc::std::expected::value_or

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

`asc::std::expected::value_or` returns the value when the object has one, and otherwise returns the alternative value provided by the caller.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Function Prototype

The following is the declaration inside class `expected<Value, Error>`; Value and Error are the owning class template parameters.

```cpp
constexpr Value value_or(const Value& fallback) const;
```

```cpp
template<class Up> constexpr Value value_or(Up&& fallback) const&;
```

```cpp
template<class Up> constexpr Value value_or(Up&& fallback) &&;
```

## Parameters

**Template Parameters (template overload)**

| Parameter | Description |
| --- | --- |
| `Up` | The source type of the alternative value; must be convertible to Value. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `fallback` | Input/Output (forwarded form) | Used as the alternative value in the corresponding state; an rvalue source may be moved. |

## Return Value

Returns Value. When there is a value, the success value is copied or moved; otherwise fallback is converted to Value.

## Constraints

- The owning expected<Value, Error> requires a valid non-void value type and an error object type; the current operation must also satisfy the prototype, parameter, and state requirements on this page. The propagation of the success value or the error value is constrained respectively by the callable and constructible conditions of the corresponding cv/ref form.

## Example

### SIMT · Supply a default tile extent

Use eight when there is no valid extent. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[4],[8]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_value_or(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    output[i] = extent.value_or(8);
}
```

## Related APIs

- [`asc::std::expected`](expected.md)
- [API list for this header](asc_std_expected.md)
