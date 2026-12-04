# asc::std::is_execution_policy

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

给定类型 `T`，在编译时判断它是否为四个执行策略类型之一。

标准语义参考：[cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution)。

## 声明

```cpp
namespace asc::std {
template<class T> struct is_execution_policy;
} // namespace asc::std
```

## 约束说明

若传入策略常量或引用的声明类型，请先确定是否需要移除顶层 `const` 和引用。此特征直接检查给定的类型。

## 调用示例

`out` 指向全局内存，可写入 7 个 `int`。模板参数是待判断的类型。四个不带修饰的策略类型都返回真；普通整数、策略常量的 `const` 类型以及引用均返回假。通过类模板的静态成员 value 读取 bool 结果。最后两项展示该类从 integral_constant 继承的两种取值方式。将策略特征对象转换为 bool 得到真，调用整数类型的特征对象得到假。预期写入 `[1, 1, 0, 0, 0, 1, 0]`。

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

## 关联API

- [本头文件的接口列表](asc_std_execution.md)
