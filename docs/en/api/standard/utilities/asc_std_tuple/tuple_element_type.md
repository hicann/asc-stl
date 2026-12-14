# asc::std::tuple_element::type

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

Header: `<asc/std/tuple>`, `<asc/std/utility>`.

`tuple_element<Index, T>::type` identifies the element type at the specified index in a supported tuple-like object.

Standard semantics reference: [cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple).

## Declaration

### Prototype 1

```cpp
// Excerpt of the declaration inside class asc::std::tuple_element; template parameters and other members are provided by the owning class.
using type = T;
```

This prototype corresponds to the headers: `<asc/std/tuple>`, `<asc/std/utility>`.

### Prototype 2

```cpp
// Excerpt of the declaration inside class asc::std::tuple_element; template parameters and other members are provided by the owning class.
using type = const tuple_element_t<Index, T>;
```

This prototype corresponds to the headers: `<asc/std/tuple>`, `<asc/std/utility>`.

### Prototype 3

```cpp
// Excerpt of the declaration inside class asc::std::tuple_element; template parameters and other members are provided by the owning class.
using type = const volatile tuple_element_t<Index, T>;
```

This prototype corresponds to the headers: `<asc/std/tuple>`, `<asc/std/utility>`.

### Prototype 4

```cpp
// Excerpt of the declaration inside class asc::std::tuple_element; template parameters and other members are provided by the owning class.
using type = volatile tuple_element_t<Index, T>;
```

This prototype corresponds to the headers: `<asc/std/tuple>`, `<asc/std/utility>`.

## Constraints

- This is a compile-time type or size query; the type must satisfy the corresponding tuple-like traits, and the index must be within the element range.

## Example

### SIMT · Build a descriptor using its declared field type

Obtain the second element’s type, store a nonnegative stride, and multiply by the row index. One thread handles each record. Input `[[2,8],[4,3]]` gives `[[16],[12]]`.

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_element_type(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    using Fields = asc::std::tuple<int, unsigned>;
    const asc::std::tuple_element<1, Fields>::type stride = static_cast<unsigned>(row[1]);
    output[i] = static_cast<int>(row[0] * stride);
}
```

## Related APIs

- [API list for this header](asc_std_tuple.md)
