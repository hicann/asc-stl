# asc::std::variant_alternative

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

`asc::std::variant_alternative` obtains the type of the alternative at the given index of a variant.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Declaration

```cpp
namespace asc::std {
template<size_t Index, class T> struct variant_alternative;

template<size_t Index, class... Types>
struct variant_alternative<Index, variant<Types...>>;

template<size_t Index, class T> struct variant_alternative<Index, const T>;
template<size_t Index, class T> struct variant_alternative<Index, volatile T>;
template<size_t Index, class T> struct variant_alternative<Index, const volatile T>;
}
```

## Constraints

- The primary template operates on a variant type; the const, volatile, and const volatile forms are partial specializations of this primary template, not another variadic primary template.

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### SIMT · Compute a half scale using its declared alternative type

Use alternative one’s type for the floating conversion before emitting an integer scale. One thread handles each record. Input `[[2],[8]]` gives `[[1],[4]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_alternative(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Parameter = asc::std::variant<int, float>;
    using Scale = typename asc::std::variant_alternative<1, Parameter>::type;
    const Scale scale = static_cast<Scale>(raw) * 0.5f;
    output[i] = static_cast<int>(scale);
}
```

## Related APIs

- [API list for this header](asc_std_variant.md)
