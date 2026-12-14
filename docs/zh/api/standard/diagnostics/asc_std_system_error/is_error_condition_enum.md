# asc::std::is_error_condition_enum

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

头文件路径为：`<asc/std/system_error>`。

检查类型 `T` 是否登记为错误条件枚举。默认模板的结果是 `false`，本头文件为 `errc` 提供结果为 `true` 的特化。

标准语义参考：[cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error)。

## 声明

```cpp
namespace asc::std {
template<class T> struct is_error_condition_enum : false_type {};
template<> struct is_error_condition_enum<errc> : true_type {};
} // namespace asc::std
```

## 约束说明

模板参数按类型精确匹配。`const errc` 和 `errc&` 都使用默认模板。 以 `Trait` 表示实例化后的类。`Trait::value_type` 是 `bool`，`Trait::type` 是所继承的 `true_type` 或 `false_type`。三种读法 `Trait::value`、`Trait{}()` 和 `static_cast<bool>(Trait{})` 给出相同的结果。

## 调用示例

### SIMT 编程 · 筛出需要扩大输出缓冲区的记录

上游文本格式化算子为每条记录写一个 `asc::std::errc`。下游按目标错误条件生成掩码，以便单独重试。模板用 `is_error_condition_enum` 约束条件类型；`errc` 已由本头注册。

```cpp
#include <asc/std/cstddef>
#include <asc/std/system_error>

template<class Condition>
__global__ void select_retry_records(const Condition* conditions, Condition target,
                                     unsigned* retry, unsigned count)
{
    static_assert(asc::std::is_error_condition_enum<Condition>::value, "expected an error condition");
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    retry[i] = conditions[i] == target;
}
```

以 `asc::std::errc` 实例化并传入 `asc::std::errc::value_too_large`。一维网格的每个线程处理一个记录，输入和输出各有 `count` 项。成功、输出空间不足、参数无效三种输入对应掩码 `[0, 1, 0]`。

## 关联API

- [本头文件的接口列表](asc_std_system_error.md)
