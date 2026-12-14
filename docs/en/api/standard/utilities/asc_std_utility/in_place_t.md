# asc::std::in_place_t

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

`asc::std::in_place_t` marks in-place construction of an object in existing storage.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Declaration

```cpp
namespace asc::std {
struct in_place_t;
} // namespace asc::std
```

## Constraints

- Provides the complete standard form.

## Example

### SIMT · Construct a workspace extent in place

Use the in-place tag to construct each supplied extent directly in optional storage. One thread handles each record. Input `[[2],[8]]` gives `[[2],[8]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>
#include <asc/std/optional>

__global__ void tile_utility_in_place_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    constexpr asc::std::in_place_t tag{};
    const asc::std::optional<int> extent(tag, raw);
    output[i] = *extent;
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
