# asc::std::tuple_element_t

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

Header: `<asc/std/tuple>`.

`asc::std::tuple_element_t` obtains the type of the element or alternative at the given index.

Standard semantics reference: [cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple).

## Declaration

```cpp
namespace asc::std {
template<size_t Index, class T> using tuple_element_t = typename tuple_element<Index, T>::type;
} // namespace asc::std
```

## Constraints

- This is a compile-time type or size query; the type must satisfy the corresponding tuple-like traits, and the index must be within the element range.

## Example

### SIMT · Use the declared type of a quantization offset

Use the first tuple element’s type for a signed offset and add it to a sample. One thread handles each record. Input `[[-2,12],[3,9]]` gives `[[10],[12]]`.

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_element_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    using Fields = asc::std::tuple<int, unsigned>;
    const asc::std::tuple_element_t<0, Fields> bias = row[0];
    output[i] = row[1] + bias;
}
```

## Related APIs

- [API list for this header](asc_std_tuple.md)
