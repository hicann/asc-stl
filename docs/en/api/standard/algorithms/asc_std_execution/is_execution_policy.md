# asc::std::is_execution_policy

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
template<class T> struct is_execution_policy;
} // namespace asc::std
```

## Constraints

When inspecting a policy constant or reference, decide whether to remove top-level const and reference qualifiers first. The trait checks the supplied type directly.

## Example

`out` points to global memory with room for 7 `int` values. The template argument is the type to inspect. It recognizes all four unqualified policy types. An integer, the const-qualified type of `seq`, and a reference each give false. Read the bool from the class template’s static value member. The last two results use the operations inherited from integral_constant. Converting the policy trait object to bool yields true, and calling the trait object for int yields false. Expected output: `[1, 1, 0, 0, 0, 1, 0]`.

```cpp
#include <asc/std/execution>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_execution_is_execution_policy(__gm__ int* out)
{
    out[0] = s::is_execution_policy<s::execution::sequenced_policy>::value && s::is_execution_policy<s::execution::parallel_policy>::value;
    out[1] = s::is_execution_policy<s::execution::unsequenced_policy>::value && s::is_execution_policy<s::execution::parallel_unsequenced_policy>::value;
    out[2] = s::is_execution_policy<int>::value;
    out[3] = s::is_execution_policy<decltype(s::execution::seq)>::value;
    out[4] = s::is_execution_policy<s::execution::sequenced_policy&>::value;
    using policy_trait = s::is_execution_policy<s::execution::parallel_policy>;
    out[5] = static_cast<bool>(policy_trait{});
    out[6] = s::is_execution_policy<int>{}();
}
```

## Related APIs

- [API list for this header](asc_std_execution.md)
