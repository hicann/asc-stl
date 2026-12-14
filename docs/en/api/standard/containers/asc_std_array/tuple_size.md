# asc::std::tuple_size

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

`asc::std::tuple_size<T>` obtains at compile time the number of elements of a supported tuple-like type, providing the result through the static member `value`. The primary template is only a declaration; concrete types are supported through partial specializations.

Standard semantics reference: [cppreference `array`](https://en.cppreference.com/w/cpp/header/array).

## Declaration

### Primary template

```cpp
namespace asc::std {
template<class T> struct tuple_size;
} // namespace asc::std
```

### Partial specializations for cv-qualified types

The following is a declaration summary in the publicly matched form. The actual implementation provides the corresponding result only when the unqualified `tuple_size<T>` is complete and has `value`; internal conditional dispatch names are omitted.

```cpp
namespace asc::std {
template<class T> struct tuple_size<const T>;
template<class T> struct tuple_size<volatile T>;
template<class T> struct tuple_size<const volatile T>;
} // namespace asc::std
```

These partial specializations keep the number of elements of the cv-unqualified type and do not remove reference qualification.

### Partial specialization for array

`<asc/std/array>` must be included; `value` equals `Size`.

```cpp
namespace asc::std {
template<class T, size_t Size> struct tuple_size<array<T, Size>>;
} // namespace asc::std
```

### Partial specialization for tuple

`<asc/std/tuple>` must be included; `value` equals `sizeof...(Types)`.

```cpp
namespace asc::std {
template<class... Types> struct tuple_size<tuple<Types...>>;
} // namespace asc::std
```

### Partial specialization for pair

`<asc/std/utility>` must be included; `value` equals 2.

```cpp
namespace asc::std {
template<class T1, class T2> struct tuple_size<pair<T1, T2>>;
} // namespace asc::std
```

### Partial specialization for integer_sequence

`<asc/std/utility>` must be included; `value` equals `sizeof...(Values)`.

```cpp
namespace asc::std {
template<class T, T... Values> struct tuple_size<integer_sequence<T, Values...>>;
} // namespace asc::std
```

### Partial specialization for complex

`<asc/std/complex>` must be included; `value` equals 2. This trait does not widen the range of component types supported by the `complex` object itself.

```cpp
namespace asc::std {
template<class T> struct tuple_size<complex<T>>;
} // namespace asc::std
```

### Partial specialization for subrange

`<asc/std/ranges>` must be included; `value` equals 2, corresponding to the start iterator and the end sentinel respectively.

```cpp
namespace asc::std {
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_size<ranges::subrange<Iter, Sent, Kind>>;
} // namespace asc::std
```

## Constraints

- `T` must be a type with a corresponding `tuple_size` partial specialization; the primary template itself does not provide `value`.
- `array<T, 0>`, an empty `tuple<>`, and an empty `integer_sequence` have 0 elements; they have no accessible element 0.
- cv-qualified types use the count of the corresponding unqualified type; reference types are not automatically converted to their referenced types.
- The common headers corresponding to each object type should be included; do not assume that `<asc/std/array>` provides all other object types merely because this page is in the array directory.
- This trait only provides the number of elements at compile time and performs no object construction, element access, memory allocation, or comparison.

## Example

### SIMD programming

The input has three channel planes containing two tiles each. Interleave the channels by spatial position. tuple_size obtains the channel count from the descriptor type at compile time. Six cores write input tiles 0, 2, 4, 1, 3, 5.

Each tile contains eight consecutive unsigned values. Use separate 32-byte-aligned buffers and launch one core per output tile. MTE3 writes the tile after the input transfer completes.

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void transpose_three_channels(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    using Channels = asc::std::array<unsigned, 3>;
    constexpr unsigned channels = asc::std::tuple_size<Channels>::value;
    const unsigned channel = tile % channels;
    const unsigned position = tile / channels;
    const unsigned source = channel * 2 + position;
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT programming

Group the signal into adjacent pairs of unsigned components. Each thread sums the squares of one pair, using tuple_size for both the input stride and the loop bound. Components range from 0 to 255. Pairs (3, 4) and (5, 12) produce [25, 169].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers.

```cpp
#include <asc/std/array>

__global__ void pair_energy(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Pair = asc::std::array<unsigned, 2>;
    constexpr auto width = asc::std::tuple_size<const Pair>::value;
    Pair samples{};
    unsigned energy = 0;
    for (unsigned c = 0; c < width; ++c) {
        samples[c] = input[width * i + c];
        energy += samples[c] * samples[c];
    }
    output[i] = energy;
}
```

The same trait gives the number of components of other descriptors. `asc::std::tuple_size<asc::std::pair<unsigned, short>>::value` is 2. A `complex<float>` and a `ranges::subrange<int*>` also have two components, the real and imaginary parts or the beginning and end. An `integer_sequence<int, 2, 4, 8>` has three elements, while a `tuple<>` and an `array<int, 0>` have zero. These types belong to `asc::std`.

## Related APIs

- [API list for this header](asc_std_array.md)
