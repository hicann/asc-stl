# asc::std::execution::parallel_unsequenced_policy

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

`parallel_unsequenced_policy` 是执行策略类型，对应的预定义常量为 `par_unseq`。函数可以用这一类型区分接收不同策略的重载。

标准语义参考：[cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution)。

## 声明

```cpp
namespace asc::std::execution {
class parallel_unsequenced_policy;
}  // namespace asc::std::execution
```

## 约束说明

在 Kernel 中可使用策略类型和常量。调用具体算法前，还需检查该算法的策略重载是否支持当前设备执行方式。策略对象本身不会启动线程或决定并行度。

## 调用示例

`out` 指向全局内存，可写入 3 个 `int`。`parallel_unsequenced_policy` 是可用花括号构造的策略类型。这里分别检查局部对象是否属于执行策略、与 `unseq` 的按值副本是否同型，以及 `par_unseq` 是否是本类型的常量。构造策略对象本身不会启动工作线程。预期写入 `[1, 0, 1]`。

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

## 关联API

- [本头文件的接口列表](asc_std_execution.md)
