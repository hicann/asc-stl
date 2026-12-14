# asc::std::tuple_element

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

Headers: `<asc/std/array>`, `<asc/std/tuple>`, `<asc/std/utility>`, `<asc/std/complex>`, `<asc/std/ranges>`; the corresponding header must be included according to the target object type.

`asc::std::tuple_element<Index, T>` obtains, through the member type `type`, the element type at the specified index in a supported tuple-like type. The primary template is only a declaration; the valid indexes and cv handling of each partial specialization are as follows.

Standard semantics reference: [cppreference `array`](https://en.cppreference.com/w/cpp/header/array).

## Declaration

### Primary template

```cpp
namespace asc::std {
template<size_t Index, class T> struct tuple_element;
} // namespace asc::std
```

### Partial specializations for cv-qualified types

```cpp
namespace asc::std {
template<size_t Index, class T> struct tuple_element<Index, const T>;
template<size_t Index, class T> struct tuple_element<Index, volatile T>;
template<size_t Index, class T> struct tuple_element<Index, const volatile T>;
} // namespace asc::std
```

Usually the same cv-qualification is added to the element type of the unqualified type; when the element type is itself a reference, the qualification rules for C++ reference types apply. The `const integer_sequence` and `const subrange` below have their own dedicated partial specializations.

### Partial specialization for array

`<asc/std/array>` must be included; when `Index < Size`, `type` is `T`.

```cpp
namespace asc::std {
template<size_t Index, class T, size_t Size>
struct tuple_element<Index, array<T, Size>>;
} // namespace asc::std
```

### Partial specialization for tuple

`<asc/std/tuple>` must be included. A non-empty tuple selects the `Index`-th type item by item; the partial specialization for an empty tuple does not provide `type`.

```cpp
namespace asc::std {
template<size_t Index, class Head, class... Tail>
struct tuple_element<Index, tuple<Head, Tail...>>;
template<class Head, class... Tail>
struct tuple_element<0, tuple<Head, Tail...>>;
template<size_t Index> struct tuple_element<Index, tuple<>>;
} // namespace asc::std
```

### Partial specialization for pair

`<asc/std/utility>` must be included; at index 0, `type` is `T1`, and at index 1, `type` is `T2`.

```cpp
namespace asc::std {
template<class T1, class T2> struct tuple_element<0, pair<T1, T2>>;
template<class T1, class T2> struct tuple_element<1, pair<T1, T2>>;
} // namespace asc::std
```

### Partial specialization for integer_sequence

`<asc/std/utility>` must be included; when `Index < sizeof...(Values)`, `type` is `T` for both of the following forms. The `const` applies to the sequence object and does not make the result of this dedicated partial specialization `const T`.

```cpp
namespace asc::std {
template<size_t Index, class T, T... Values>
struct tuple_element<Index, integer_sequence<T, Values...>>;
template<size_t Index, class T, T... Values>
struct tuple_element<Index, const integer_sequence<T, Values...>>;
} // namespace asc::std
```

### Partial specialization for complex

`<asc/std/complex>` must be included; indexes 0 and 1 correspond to the real and imaginary parts respectively, and `type` is `T` for both. This trait does not widen the range of component types supported by the `complex` object itself.

```cpp
namespace asc::std {
template<size_t Index, class T> struct tuple_element<Index, complex<T>>;
} // namespace asc::std
```

### Partial specialization for subrange

`<asc/std/ranges>` must be included; at index 0, `type` is `Iter`, and at index 1, `type` is `Sent`. The dedicated partial specializations for `const subrange` also return these two types, without adding `const`.

```cpp
namespace asc::std {
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<0, ranges::subrange<Iter, Sent, Kind>>;
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<1, ranges::subrange<Iter, Sent, Kind>>;
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<0, const ranges::subrange<Iter, Sent, Kind>>;
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<1, const ranges::subrange<Iter, Sent, Kind>>;
} // namespace asc::std
```

## Constraints

- `T` must have a corresponding `tuple_element` partial specialization; the primary template itself does not provide `type`, and reference types are not automatically converted to their referenced types.
- `Index` starts from 0 and must be less than the number of elements of the corresponding type. An empty array, an empty tuple, and an empty `integer_sequence` have no valid element indexes.
- `type` describes the element type; it is not an element access and does not create or copy objects; to access object elements, use the corresponding `get` interface.
- cv-qualification is usually propagated to the element type; `const integer_sequence` and `const subrange` are handled by the dedicated partial specializations listed above.
- The common headers corresponding to each type should be included; the instantiation conditions of each object type itself must still be satisfied, for example ASC complex objects currently support only `complex<float>`.

## Example

### SIMD programming

Four source tiles form two groups of two. The descriptor stores the group and the within-group offset. The control code obtains the offset type from tuple_element_t. Emit the second group first, yielding tile order 2, 3, 0, 1.

Each tile contains eight adjacent unsigned values. Launch four cores with separate 32-byte-aligned input and output buffers of 32 elements each.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void unpack_tile_descriptor(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    using Tile = asc::std::array<unsigned, 2>;
    const Tile position{{1 - tile / 2, tile % 2}};
    using Offset = asc::std::tuple_element_t<1, Tile>;
    const Offset source = position[0] * 2 + position[1];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Each thread computes the peak-to-peak range of two samples. The helper derives its return type from the window type and subtracts the smaller value from the larger. Inputs (3, 9), (8, 2), (7, 7) yield [6, 6, 0].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

template <class Window>
CANN_ASC_STL_API asc::std::tuple_element_t<0, Window> amplitude(const Window& w)
{
    return w[0] < w[1] ? w[1] - w[0] : w[0] - w[1];
}

__global__ void peak_to_peak(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::array<unsigned, 2> window{{input[2 * i], input[2 * i + 1]}};
    output[i] = amplitude(window);
}
```

When the window type changes, its specialization supplies the element type. For example, `asc::std::tuple_element_t<1, asc::std::pair<unsigned, short>>` is `short`. Both complex components have the scalar type, an integer sequence uses its integer type, and subrange indices 0 and 1 denote its iterator and sentinel types. The element of a const-qualified `asc::std::tuple<int&>` is still `int&`.

## Related APIs

- [API list for this header](asc_std_array.md)
