# asc::std::execution::par_unseq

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

`par_unseq` has declared type `const parallel_unsequenced_policy`. Pass it by value to a function that accepts this policy type.

Standard semantics reference: [cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution).

## Declaration

```cpp
namespace asc::std::execution {
inline constexpr parallel_unsequenced_policy par_unseq{};
}  // namespace asc::std::execution
```

## Constraints

Policy types and constants can be used inside a kernel. To call an algorithm, check that its policy overload supports the current device mode. The policy object itself does not launch threads or set their number.

## Example

`out` points to global memory with room for 3 `int` values. The policy constant `par_unseq` has type `const parallel_unsequenced_policy`. Copying it by value with `auto` gives a `parallel_unsequenced_policy`. The two local `policy_id` overloads illustrate selecting a function by argument type. Their integer results are labels chosen for this example. Expected output: `[1, 4, 3]`.

```cpp
#include <asc/std/execution>
#include <asc/std/type_traits>

namespace s = asc::std;

__aicore__ inline int policy_id(s::execution::parallel_unsequenced_policy) { return 4; }
__aicore__ inline int policy_id(s::execution::unsequenced_policy) { return 3; }

extern "C" __global__ __vector__ void example_execution_execution_par_unseq(__gm__ int* out)
{
    using policy = s::execution::parallel_unsequenced_policy;
    static_assert(s::is_same_v<decltype(s::execution::par_unseq), const policy>);
    auto copy = s::execution::par_unseq;
    out[0] = s::is_execution_policy_v<decltype(copy)>;
    out[1] = policy_id(copy);
    out[2] = policy_id(s::execution::unseq);
}
```

## Related APIs

- [API list for this header](asc_std_execution.md)
