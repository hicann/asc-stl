# asc::std::is_error_code_enum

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

Tests whether `T` is registered as an error-code enumeration. The primary template gives `false`, including for `errc`.

Standard semantics reference: [cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error).

## Declaration

```cpp
namespace asc::std {
template<class T> struct is_error_code_enum : false_type {};
} // namespace asc::std
```

## Constraints

Pass the type itself as `T`. No enumeration value is needed. For an instantiated trait `Trait`, `Trait::value_type` is `bool` and `Trait::type` is the inherited `true_type` or `false_type`. Reading `Trait::value`, calling `Trait{}()`, and converting `Trait{}` to `bool` give the same result.

## Example

For a single-core launch, `out` must hold at least 3 `int` values. The template argument is the type to inspect. Neither the local enum nor errc is registered as an error-code enum, so the first two values are zero. The two named errc values can still be distinguished. Expected output: `[0, 0, 1]`.

```cpp
#include <asc/std/system_error>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_system_error_is_error_code_enum(__gm__ int* out)
{
    enum class LocalCode { missing };
    using Trait = s::is_error_code_enum<s::errc>;
    static_assert(s::is_same_v<Trait::value_type, bool>);
    static_assert(s::is_same_v<Trait::type, s::false_type>);
    static_assert(Trait{}() == Trait::value);
    out[0] = s::is_error_code_enum<LocalCode>::value;
    out[1] = static_cast<bool>(Trait{});
    out[2] = s::errc::invalid_argument != s::errc::result_out_of_range;
}
```

## Related APIs

- [API list for this header](asc_std_system_error.md)
