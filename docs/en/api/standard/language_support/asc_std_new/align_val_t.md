# asc::std::align_val_t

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

Header: `<asc/std/new>`.

This scoped enum expresses an alignment in bytes. Global placement new accepts a caller-provided address. The caller is responsible for aligning that address for the object.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

The underlying type is the size_t type provided by the compiler; this is a scoped enum of ASC-STL itself.

```cpp
namespace asc::std {
enum class align_val_t : __SIZE_TYPE__ {};
}
```

## Constraints

- The caller must provide storage with sufficient alignment and capacity for the target type. Constructing the enum supplies no storage.

## Example

The kernel writes 4 integers to `out` in global memory. align_val_t is a scoped enum carrying an alignment in bytes. The example helper checks the address alignment and capacity required for its 32-byte workspace. Constructing the enum with 32 does not change the storage layout. Expected output: `[32, 0, 1, 0]`.

```cpp
#include <asc/std/new>
#include <asc/std/cstddef>

namespace s = asc::std;

CANN_ASC_STL_API bool reserve(unsigned char* storage, s::size_t bytes, s::align_val_t alignment)
{
    using address_type = __UINTPTR_TYPE__;
    const auto n = static_cast<s::size_t>(alignment);
    return n == 32 && bytes >= 32 && reinterpret_cast<address_type>(storage) % n == 0;
}

extern "C" __global__ __vector__ void example_new_align_val_t(__gm__ int* out)
{
    alignas(32) unsigned char storage[32]{};
    const s::align_val_t requested{32};
    const s::align_val_t smaller{16};
    out[0] = static_cast<int>(requested);
    out[1] = requested == smaller;
    out[2] = static_cast<int>(reserve(storage, sizeof(storage), requested));
    out[3] = static_cast<int>(reserve(storage, 8, requested));
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
