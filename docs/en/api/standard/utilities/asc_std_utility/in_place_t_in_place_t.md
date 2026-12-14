# asc::std::in_place_t::in_place_t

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

`asc::std::in_place_t::in_place_t` initializes an `in_place_t` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Function Prototype

### Prototype 1

```cpp
constexpr in_place_t() noexcept;
```

### Prototype 2

```cpp
constexpr in_place_t(const in_place_t& other);
```

### Prototype 3

```cpp
constexpr in_place_t(in_place_t&& other);
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The source object of the construction; this object is initialized from its corresponding member or underlying state, and the rvalue form may move that state. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input/Output | The source object of the construction; this object is initialized from its corresponding member or underlying state, and the rvalue form may move that state. |

## Return Value

No return value.

## Constraints

- Provides the complete standard form.

## Example

### SIMT · Construct a workspace extent in place

Use the in-place tag to construct each supplied extent directly in optional storage. One thread handles each record. Input `[[2],[8]]` gives `[[2],[8]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>
#include <asc/std/optional>

__global__ void tile_utility_in_place_t_in_place_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    const asc::std::optional<int> extent(asc::std::in_place_t{}, raw);
    output[i] = *extent;
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
