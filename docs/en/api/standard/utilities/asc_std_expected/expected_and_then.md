# asc::std::expected::and_then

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

`asc::std::expected::and_then` calls the function when a valid value is held, and propagates the state object it returns.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Function Prototype

The following is inside class `expected<Value, Error>`. The return type is determined by the call result of function and the value/error propagation rules of this operation.

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) &;
```

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) const&;
```

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) &&;
```

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) const&&;
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Fun` | The callable object type accepting the success value with the corresponding cv/ref qualification; the expected returned by the function is used as the result. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `function` | Input/Output | Called with the success value only when the object is in the success state; arguments are passed according to the &, const&, &&, or const&& form of this object. |

## Return Value

Returns an expected state object: the called branch uses the expected returned by the function as the result; the uncalled branch propagates the original error. The lvalue form propagates from the corresponding lvalue, and the rvalue form may move; the return type is determined by the callable result and the corresponding state type.

## Constraints

- After removing references and top-level cv-qualifiers, the callback result must be an `expected` specialization with a non-void value type and exactly the same error type `Error`. When the callback is skipped, the original error is propagated with the cv-qualification and value category of the current object.
- Fun is the only member template parameter; the caller does not provide additional success-value or error template parameters. The callable result and the state of the uncalled branch must satisfy the construction and type-matching requirements.

- The owning expected<Value, Error> requires a valid non-void value type and an error object type; the current operation must also satisfy the prototype, parameter, and state requirements on this page. The propagation of the success value or the error value is constrained respectively by the callable and constructible conditions of the corresponding cv/ref form.

## Example

### SIMT · Chain extent validation and byte conversion

Convert up to 64 elements to bytes on success. Propagate an invalid original extent unchanged. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[16],[-2]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_and_then(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    const auto bytes = extent.and_then([](int n) {
        return n <= 64 ? Extent(n * 4) : Extent(asc::std::unexpect, 3u);
    });
    output[i] = bytes ? *bytes : -static_cast<int>(bytes.error());
}
```

## Related APIs

- [`asc::std::expected`](expected.md)
- [API list for this header](asc_std_expected.md)
