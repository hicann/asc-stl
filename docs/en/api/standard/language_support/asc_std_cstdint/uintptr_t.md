# asc::std::uintptr_t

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

Header: `<asc/std/cstdint>`.

`asc::std::uintptr_t` is an unsigned integer type capable of storing a converted `void*`. Converting it back yields a pointer equal to the original.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

```cpp
namespace asc::std {
using ::uintptr_t;
} // namespace asc::std
```

## Constraints

For an object pointer, convert to `void*` before the round trip. An integer address alone gives no information about whether an object can be accessed there.

## Example

The kernel writes 2 integers to `out` in global memory. Convert a void pointer to a kernel-local int into uintptr_t, then back to a void pointer. The reconstructed address compares equal to the original. Converting −1 to the unsigned integer type gives its maximum. Expected output: `[1, 1]`.

```cpp
#include <asc/std/cstdint>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_uintptr_t(__gm__ int* out)
{
    using T = s::uintptr_t;
    int sample = 7;
    void* address = &sample;
    T saved = reinterpret_cast<T>(address);
    void* restored = reinterpret_cast<void*>(saved);
    out[0] = restored == address;
    out[1] = static_cast<T>(-1) > 0;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
