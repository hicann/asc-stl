# asc::std::nothrow_t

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

This tag type can be passed as a function argument to select a failure-handling convention. The receiving function implements that behavior.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Declaration

```cpp
namespace asc::std {
struct nothrow_t {
    explicit nothrow_t() = default;
};
} // namespace asc::std
```

## Constraints

- This ASC-STL tag is distinct from the native standard library type. This header provides no dynamic allocation overload taking this tag.

## Example

The kernel writes 4 integers to `out` in global memory. nothrow_t is an empty tag with an explicit default constructor. It is not constructible from int. Both a named tag and a temporary select the same helper. Its only valid index reads 7. Index 1 returns a null pointer. Expected output: `[1, 0, 7, 1]`.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

CANN_ASC_STL_API int* find_slot(int* base, int count, int index, s::nothrow_t) noexcept
{
    return index >= 0 && index < count ? base + index : nullptr;
}

extern "C" __global__ __vector__ void example_new_nothrow_t(__gm__ int* out)
{
    s::nothrow_t tag{};
    int data[] = {7};
    out[0] = s::is_empty_v<s::nothrow_t>;
    out[1] = s::is_constructible_v<s::nothrow_t, int>;
    out[2] = *find_slot(data, 1, 0, tag);
    out[3] = find_slot(data, 1, 1, s::nothrow_t{}) == nullptr;
}
```

Expected compilation failure. The global placement overload supplied by this header takes a void* as its second parameter. The header supplies no heap allocation overload accepting asc::std::nothrow_t.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_new_nothrow_t(__gm__ int* out)
{
    void* ptr = ::operator new(sizeof(int), s::nothrow);
    out[0] = ptr != nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
