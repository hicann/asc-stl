# asc::std::is_error_condition_enum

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

Header: `<asc/std/system_error>`.

Tests whether `T` is registered as an error-condition enumeration. The primary template gives `false`. The specialization for `errc` gives `true`.

Standard semantics reference: [cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error).

## Declaration

```cpp
namespace asc::std {
template<class T> struct is_error_condition_enum : false_type {};
template<> struct is_error_condition_enum<errc> : true_type {};
} // namespace asc::std
```

## Constraints

The specialization matches the exact type. Both `const errc` and `errc&` select the primary template. For an instantiated trait `Trait`, `Trait::value_type` is `bool` and `Trait::type` is the inherited `true_type` or `false_type`. Reading `Trait::value`, calling `Trait{}()`, and converting `Trait{}` to `bool` give the same result.

## Example

Run on one AI Core with room for four ints in global memory at out. The exact errc type selects the specialization. Both int and const errc use the default. The last slot converts a specialized trait object to bool. Expected output: `[1, 0, 0, 1]`.

```cpp
#include <asc/std/system_error>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_system_error_is_error_condition_enum(__gm__ int* out)
{
    using Trait = s::is_error_condition_enum<s::errc>;
    static_assert(s::is_same_v<Trait::value_type, bool>);
    static_assert(s::is_same_v<Trait::type, s::true_type>);
    static_assert(Trait{}() == Trait::value);
    out[0] = s::is_error_condition_enum<s::errc>::value;
    out[1] = s::is_error_condition_enum<int>::value;
    out[2] = s::is_error_condition_enum<const s::errc>::value;
    out[3] = static_cast<bool>(s::is_error_condition_enum<s::errc>{});
}
```

## Related APIs

- [API list for this header](asc_std_system_error.md)
