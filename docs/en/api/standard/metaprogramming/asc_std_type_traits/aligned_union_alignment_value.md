# asc::std::aligned_union::alignment_value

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

Header: `<asc/std/type_traits>`.

`asc::std::aligned_union::alignment_value` provides at compile time the value or alignment requirement of the corresponding type trait.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

`alignment_value` is a static `constexpr size_t` integral constant of `aligned_union<Len, First, Types...>` that can be used in constant expressions; its value is the maximum of the alignment values of all the listed types.

```cpp
using storage = asc::std::aligned_union<16, int, float>;
static_assert(storage::alignment_value == (alignof(int) > alignof(float) ? alignof(int) : alignof(float)));
```

## Constraints

- The type parameter list must be non-empty, and each listed type must be usable with `sizeof` and `alignof`.
- `alignment_value` is the maximum of the alignment values of the listed types; the storage size is at least the maximum of `Len` and the sizes of the listed types, rounded up to the alignment requirement.
- The result is a raw storage type; before using an object stored in it, the object's lifetime must be correctly established, and after use it must be destroyed according to its type.

## Example

### SIMT programming: Stage a fixed-width descriptor by its byte representation

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the intersected masks.

```cpp
#include <asc/std/type_traits>
#include <asc/std/cstring>

namespace traits_aligned_union_alignment_value {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Storage = asc::std::aligned_union<sizeof(T), T, float>;
    alignas(Storage::alignment_value) unsigned char bytes[sizeof(T)];
    asc::std::memcpy(&bytes, &x, sizeof(T));
    T restored{};
    asc::std::memcpy(&restored, &bytes, sizeof(T));
    return restored & y;
}
}

__global__ void run_aligned_union_alignment_value(const unsigned* left, const unsigned* right,
                          unsigned* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_aligned_union_alignment_value::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [`asc::std::aligned_union`](aligned_union.md)
- [API list for this header](asc_std_type_traits.md)
