# asc::std::destroying_delete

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

`asc::std::destroying_delete` is a constant object of type `destroying_delete_t` that, starting from C++17, can be used as a tag argument for ordinary overloads.

## Declaration

```cpp
namespace asc::std {
inline constexpr destroying_delete_t destroying_delete{};
} // namespace asc::std
```

## Constraints

- The object itself holds no resources and performs no destruction or release operations.
- This vocabulary type does not change the compiler's delete expressions or destroying delete rules.

## Example

The kernel writes 2 integers to `out` in global memory. destroying_delete is a tag constant. The caller supplies the storage, and the helper explicitly calls the record destructor when passed the tag. The count advances from 0 to 1. Storage remains part of the kernel’s local buffer. Expected output: `[0, 1]`.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

struct record {
    int* destroyed;
    CANN_ASC_STL_API ~record() { ++*destroyed; }
};
CANN_ASC_STL_API void finish(record* value, s::destroying_delete_t) noexcept
{
    value->~record();
}

extern "C" __global__ __vector__ void example_new_destroying_delete(__gm__ int* out)
{
    static_assert(s::is_same_v<decltype(s::destroying_delete), const s::destroying_delete_t>);
    int destroyed = 0;
    alignas(record) unsigned char storage[sizeof(record)];
    auto* p = ::new (static_cast<void*>(storage)) record{&destroyed};
    out[0] = destroyed;
    finish(p, s::destroying_delete);
    out[1] = destroyed;
}
```

## Related APIs

- [`asc::std::destroying_delete_t`](destroying_delete_t.md)
- [API list for this header](asc_std_new.md)
