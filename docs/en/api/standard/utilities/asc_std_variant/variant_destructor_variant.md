# asc::std::variant::~variant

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

Header: `<asc/std/variant>`.

`asc::std::variant::~variant` destroys a `variant` object and ends its lifetime.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Function Prototype

```cpp
~variant();
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

- When there is no active alternative, no alternative object is destroyed; when an active alternative exists, only that one is destroyed, exactly once.

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### SIMT · Export a value before its temporary payload expires

Consume the active alternative inside its local scope and publish the saved numeric value afterward. One thread handles each record. Input `[[-2],[4]]` gives `[[-2],[4]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_destructor_variant(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    int decoded;
    {
        asc::std::variant<int, unsigned> temporary(raw);
        decoded = asc::std::get<int>(temporary);
    }
    output[i] = decoded;
}
```

## Related APIs

- [API list for this header](asc_std_variant.md)
