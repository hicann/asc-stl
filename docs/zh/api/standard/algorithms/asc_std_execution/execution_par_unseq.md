# asc::std::execution::par_unseq

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/std/execution>`。

`par_unseq` 的声明类型是 `const parallel_unsequenced_policy`，按值传参后得到策略类型的副本。

标准语义参考：[cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution)。

## 声明

```cpp
namespace asc::std::execution {
inline constexpr parallel_unsequenced_policy par_unseq{};
}  // namespace asc::std::execution
```

## 约束说明

在 Kernel 中可使用策略类型和常量。调用具体算法前，还需检查该算法的策略重载是否支持当前设备执行方式。策略对象本身不会启动线程或决定并行度。

## 调用示例

`out` 指向全局内存，可写入 3 个 `int`。`par_unseq` 是类型为 `const parallel_unsequenced_policy` 的策略常量。用 `auto` 按值复制后，副本的类型为 `parallel_unsequenced_policy`。示例用两个自定义的 `policy_id` 重载演示如何按策略类型选择函数，返回的数字是本例约定的标记。预期写入 `[1, 4, 3]`。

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

## 关联API

- [本头文件的接口列表](asc_std_execution.md)
