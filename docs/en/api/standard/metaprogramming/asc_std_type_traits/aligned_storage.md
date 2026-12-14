# asc::std::aligned_storage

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

`asc::std::aligned_storage` computes a raw storage type that satisfies the specified size and alignment.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

`asc::std::aligned_storage<Len, Align>::type` is a trivial standard-layout storage type that holds at least `Len` bytes and satisfies the alignment `Align`. `Align` may be omitted; it defaults to the largest value not greater than `Len` chosen by the implementation from the alignment values of supported fundamental types.

The following shows the usage of explicit alignment and default alignment:

```cpp
using ExplicitStorage = asc::std::aligned_storage<16, 8>::type;
using DefaultStorage = asc::std::aligned_storage<16>::type;
```

## Constraints

- `Len > 0`; an explicit `Align` must be an alignment value supported by the implementation.
- The storage itself is not a constructed target object; it can be accessed as the target type only after placement construction.

## Example

### SIMT programming: Stage a fixed-width descriptor by its byte representation

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the intersected masks.

```cpp
#include <asc/std/type_traits>
#include <asc/std/cstring>

namespace traits_aligned_storage {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Storage = typename asc::std::aligned_storage<sizeof(T), alignof(T)>::type;
    Storage bytes;
    asc::std::memcpy(&bytes, &x, sizeof(T));
    T restored{};
    asc::std::memcpy(&restored, &bytes, sizeof(T));
    return restored & y;
}
}

__global__ void run_aligned_storage(const unsigned* left, const unsigned* right,
                          unsigned* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_aligned_storage::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
