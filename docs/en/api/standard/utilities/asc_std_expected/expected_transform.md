# asc::std::expected::transform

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

`asc::std::expected::transform` transforms the value when a valid value is held, and wraps the result as a state object of the same kind.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Function Prototype

The following is inside class `expected<Value, Error>`. The return type is determined by the call result of function and the value/error propagation rules of this operation.

```cpp
template<class Fun>
constexpr auto transform(Fun&& function) &;
```

```cpp
template<class Fun>
constexpr auto transform(Fun&& function) const&;
```

```cpp
template<class Fun>
constexpr auto transform(Fun&& function) &&;
```

```cpp
template<class Fun>
constexpr auto transform(Fun&& function) const&&;
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Fun` | The callable object type accepting the success value with the corresponding cv/ref qualification; the transformed success value type is wrapped as an expected. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `function` | Input/Output | Called with the success value only when the object is in the success state; arguments are passed according to the &, const&, &&, or const&& form of this object. |

## Return Value

Returns an expected state object: the called branch wraps the transformed success value type as an expected; the uncalled branch propagates the original error. The lvalue form propagates from the corresponding lvalue, and the rvalue form may move; the return type is determined by the callable result and the corresponding state type.

## Constraints

- The callback can be a member function pointer. The new value type is the callback return type without top-level cv-qualifiers and must be a valid non-reference object type. When the callback is skipped, the other alternative retains the cv-qualification and value category of the current object during propagation.
- Fun is the only member template parameter; the caller does not provide additional success-value or error template parameters. The callable result and the state of the uncalled branch must satisfy the construction and type-matching requirements.

- Supports all cv/ref-qualified forms.
- Callable objects and result construction on the device side must not throw exceptions.

## Example

### SIMT · Transform an available extent to bytes

Transform the success value to bytes while preserving the failure code. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[16],[-2]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_transform(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    const auto bytes = extent.transform([](int n) { return 4 * n; });
    output[i] = bytes ? *bytes : -static_cast<int>(bytes.error());
}
```

## Related APIs

- [`asc::std::expected`](expected.md)
- [API list for this header](asc_std_expected.md)
