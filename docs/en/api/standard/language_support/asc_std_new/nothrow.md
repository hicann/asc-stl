# asc::std::nothrow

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

This constant can be passed as a function argument to select a failure-handling convention. The receiving function implements that behavior.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

```cpp
namespace asc::std {
inline constexpr nothrow_t nothrow{};
} // namespace asc::std
```

## Constraints

- This ASC-STL tag is distinct from the native standard library type. This header provides no dynamic allocation overload taking this tag.

## Example

The kernel writes 3 integers to `out` in global memory. The nothrow object has type const nothrow_t. The example function uses this tag to select a lookup that returns a null pointer on failure. Index 1 holds 9. Indices 2 and −1 are outside the two available slots. The function only examines existing storage. Expected output: `[9, 1, 1]`.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

CANN_ASC_STL_API int* find_slot(int* base, int count, int index, s::nothrow_t) noexcept
{
    return index >= 0 && index < count ? base + index : nullptr;
}

extern "C" __global__ __vector__ void example_new_nothrow(__gm__ int* out)
{
    static_assert(s::is_same_v<decltype(s::nothrow), const s::nothrow_t>);
    int data[] = {4, 9};
    int* found = find_slot(data, 2, 1, s::nothrow);
    out[0] = *found;
    out[1] = find_slot(data, 2, 2, s::nothrow) == nullptr;
    out[2] = find_slot(data, 2, -1, s::nothrow) == nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
