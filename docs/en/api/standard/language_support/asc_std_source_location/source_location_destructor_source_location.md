# asc::std::source_location::~source_location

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

Header: `<asc/std/source_location>`.

`asc::std::source_location::~source_location` destroys the `source_location` object and ends its lifetime.

Standard semantics reference: [cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location).

## Function Prototype

```cpp
#if __cplusplus >= 202002L
constexpr ~source_location() noexcept;
#else
~source_location() noexcept;
#endif
```

## Parameters

No parameters.

## Return Value

No return value.

## Constraints

The destructor is implicitly generated and runs when an object leaves scope. It does not release the storage pointed to by either name.

## Example

The kernel writes one integer to `out` in global memory. Leaving the inner scope automatically destroys the local location object without arguments. Its line was copied into a separate unsigned integer, which still holds 43 after the scope ends. Expected output: `[43]`.

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_destructor_source_location(__gm__ int* out)
{
    s::uint_least32_t saved = 0;
    {
        const auto here = s::source_location::current(nullptr, nullptr, 43, 2);
        saved = here.line();
    }
    out[0] = static_cast<int>(saved);
}
```

## Related APIs

- [API list for this header](asc_std_source_location.md)
