# asc::std::is_execution_policy_v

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

Header: `<asc/std/execution>`.

Tests at compile time whether the type `T` is one of the four execution policy types.

Standard semantics reference: [cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution).

## Declaration

```cpp
namespace asc::std {
template <class T>
inline constexpr bool is_execution_policy_v = asc::std::is_execution_policy<T>::value;
}  // namespace asc::std
```

## Constraints

When inspecting a policy constant or reference, decide whether to remove top-level const and reference qualifiers first. The trait checks the supplied type directly.

## Example

`out` points to global memory with room for 7 `int` values. The template argument is the type to inspect. It recognizes all four unqualified policy types. An integer, the const-qualified type of `seq`, and a reference each give false. The variable template directly supplies a bool. The last two checks use the same named constant. Its lvalue reference type is rejected. Removing the reference and then the top-level const recovers the policy type. Expected output: `[1, 1, 0, 0, 0, 0, 1]`.

```cpp
#include <asc/std/execution>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_execution_is_execution_policy_v(__gm__ int* out)
{
    out[0] = s::is_execution_policy_v<s::execution::sequenced_policy> && s::is_execution_policy_v<s::execution::parallel_policy>;
    out[1] = s::is_execution_policy_v<s::execution::unsequenced_policy> && s::is_execution_policy_v<s::execution::parallel_unsequenced_policy>;
    out[2] = s::is_execution_policy_v<int>;
    out[3] = s::is_execution_policy_v<decltype(s::execution::seq)>;
    out[4] = s::is_execution_policy_v<s::execution::sequenced_policy&>;
    using argument = decltype((s::execution::seq));
    using bare = s::remove_cv_t<s::remove_reference_t<argument>>;
    out[5] = s::is_execution_policy_v<argument>;
    out[6] = s::is_execution_policy_v<bare>;
}
```

## Related APIs

- [API list for this header](asc_std_execution.md)
