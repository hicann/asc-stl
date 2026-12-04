# asc::std::execution::parallel_unsequenced_policy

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

`parallel_unsequenced_policy` is the type of the predefined policy constant `par_unseq`. Functions can use this type to distinguish overloads that take different policies.

Standard semantics reference: [cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution).

## Declaration

```cpp
namespace asc::std::execution {
class parallel_unsequenced_policy;
}  // namespace asc::std::execution
```

## Constraints

Policy types and constants can be used inside a kernel. To call an algorithm, check that its policy overload supports the current device mode. The policy object itself does not launch threads or set their number.

## Example

`out` points to global memory with room for 3 `int` values. Construct a local `parallel_unsequenced_policy` with empty braces. The three checks ask whether the object is an execution policy, whether its type matches a copy of `unseq`, and whether `par_unseq` is a constant of this type. Constructing a policy object does not start a worker. Expected output: `[1, 0, 1]`.

```cpp
#include <asc/std/execution>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_execution_execution_parallel_unsequenced_policy(__gm__ int* out)
{
    using policy = s::execution::parallel_unsequenced_policy;
    policy p{};
    auto other = s::execution::unseq;
    out[0] = s::is_execution_policy<decltype(p)>::value;
    out[1] = s::is_same_v<policy, decltype(other)>;
    out[2] = s::is_same_v<const policy, decltype(s::execution::par_unseq)>;
}
```

## Related APIs

- [API list for this header](asc_std_execution.md)
