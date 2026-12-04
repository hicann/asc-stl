# asc::std::is_error_code_enum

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

检查类型 `T` 是否登记为错误码枚举。默认模板的结果是 `false`，本头文件没有为 `errc` 提供错误码特化。

标准语义参考：[cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error)。

## 声明

```cpp
namespace asc::std {
template<class T> struct is_error_code_enum : false_type {};
} // namespace asc::std
```

## 约束说明

模板参数 `T` 是类型，不需要传入枚举值。 以 `Trait` 表示实例化后的类。`Trait::value_type` 是 `bool`，`Trait::type` 是所继承的 `true_type` 或 `false_type`。三种读法 `Trait::value`、`Trait{}()` 和 `static_cast<bool>(Trait{})` 给出相同的结果。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。模板参数是要检查的类型。普通枚举以及本库的 errc 都没有注册为错误码枚举，因此前两项为 0。errc 中的参数错误和超出范围仍可直接区分。预期写入 `[0, 0, 1]`。

```cpp
#include <asc/std/system_error>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_system_error_is_error_code_enum(__gm__ int* out)
{
    enum class LocalCode { missing };
    using Trait = s::is_error_code_enum<s::errc>;
    static_assert(s::is_same_v<Trait::value_type, bool>);
    static_assert(s::is_same_v<Trait::type, s::false_type>);
    static_assert(Trait{}() == Trait::value);
    out[0] = s::is_error_code_enum<LocalCode>::value;
    out[1] = static_cast<bool>(Trait{});
    out[2] = s::errc::invalid_argument != s::errc::result_out_of_range;
}
```

## 关联API

- [本头文件的接口列表](asc_std_system_error.md)
