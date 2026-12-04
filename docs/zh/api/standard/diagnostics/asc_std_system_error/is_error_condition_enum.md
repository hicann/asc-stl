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

以一个 AI Core 执行，out 指向可写 4 个 int 的全局内存。errc 命中显式特化；int 和 const errc 均使用默认模板。最后将已特化的特征对象转换为 bool。预期写入 `[1, 0, 0, 1]`。

```cpp
#include <asc/std/system_error>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_system_error_is_error_condition_enum(__gm__ int* out)
{
    using Trait = s::is_error_condition_enum<s::errc>;
    static_assert(s::is_same_v<Trait::value_type, bool>);
    static_assert(s::is_same_v<Trait::type, s::true_type>);
    static_assert(Trait{}() == Trait::value);
    out[0] = s::is_error_condition_enum<s::errc>::value;
    out[1] = s::is_error_condition_enum<int>::value;
    out[2] = s::is_error_condition_enum<const s::errc>::value;
    out[3] = static_cast<bool>(s::is_error_condition_enum<s::errc>{});
}
```

## 关联API

- [本头文件的接口列表](asc_std_system_error.md)
