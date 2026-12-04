# asc::std::is_execution_policy_v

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
template <class T>
inline constexpr bool is_execution_policy_v = asc::std::is_execution_policy<T>::value;
}  // namespace asc::std
```

## 约束说明

若传入策略常量或引用的声明类型，请先确定是否需要移除顶层 `const` 和引用。此特征直接检查给定的类型。

## 调用示例

`out` 指向全局内存，可写入 7 个 `int`。模板参数是待判断的类型。四个不带修饰的策略类型都返回真；普通整数、策略常量的 `const` 类型以及引用均返回假。变量模板直接给出 bool 值。最后两项使用同一个表达式：具名常量是 const 左值，保留引用时结果为假；依次移除引用和顶层 const 后结果为真。预期写入 `[1, 1, 0, 0, 0, 0, 1]`。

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

## 关联API

- [本头文件的接口列表](asc_std_execution.md)
