# asc::std::unreachable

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

Header: `<asc/std/utility>`.

`asc::std::unreachable` declares that control flow cannot reach the current position; violating the precondition is undefined behavior.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Function Prototype

```cpp
namespace asc::std {
void unreachable() noexcept;
} // namespace asc::std
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

- to_underlying accepts enumeration types only.
- unreachable keeps the standard semantic preconditions but does not add the noreturn attribute, which the current toolchain does not support.

## Example

### SIMT · Cover both arms of a Boolean dispatch

Normalize arbitrary input to bool. Both switch cases return, making the final marker unreachable for every input value. One thread handles each record. Input `[[-1],[0],[1]]` gives `[[8],[0],[8]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_unreachable(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    const bool enabled = raw != 0;
    switch (static_cast<unsigned>(enabled)) {
    case 0:
        output[i] = 0;
        return;
    case 1:
        output[i] = 8;
        return;
    }
    asc::std::unreachable();
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
