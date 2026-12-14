# asc::std::variant_size_v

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

`asc::std::variant_size_v` gives the number of alternatives at compile time.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Declaration

```cpp
namespace asc::std {
template<class T> inline constexpr size_t variant_size_v = variant_size<T>::value;
}
```

## Constraints

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### SIMT · Validate encoded alternative IDs

Negative IDs and IDs at or beyond the alternative count are invalid. One thread handles each record. Input `[[-1],[0],[1],[2]]` gives `[[0],[1],[1],[0]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_size_v(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Parameter = asc::std::variant<int, float>;
    constexpr auto alternatives = asc::std::variant_size_v<Parameter>;
    output[i] = raw >= 0 && static_cast<unsigned>(raw) < alternatives;
}
```

## Related APIs

- [API list for this header](asc_std_variant.md)
