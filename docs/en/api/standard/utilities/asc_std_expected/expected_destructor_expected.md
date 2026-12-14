# asc::std::expected::~expected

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

`asc::std::expected::~expected` destroys an `expected` object and ends its lifetime.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Function Prototype

```cpp
constexpr ~expected();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

- The owning expected<Value, Error> requires a valid non-void value type and an error object type; the current operation must also satisfy the prototype, parameter, and state requirements on this page.

## Example

### SIMT · Finish a scoped validation result

Nonnegative inputs are usable tile IDs. Negative input indicates an invalid ID. Emit the selected value or diagnostic record. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[4],[-1]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_destructor_expected(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    int length = -1;
    {
        using Result = asc::std::expected<int, int>;
        Result result = raw >= 0 ? Result(raw) : Result(asc::std::unexpect, 1);
        if (result) {
            length = *result;
        }
    }
    output[i] = length;
}
```

## Related APIs

- [API list for this header](asc_std_expected.md)
