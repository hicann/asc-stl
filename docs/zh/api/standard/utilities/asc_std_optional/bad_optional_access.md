# asc::std::bad_optional_access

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

头文件为 `<asc/std/optional>`。

表示在没有值的 `optional<T>` 上调用了 `value()`。

从 C++17 起，支持具备系统头 `<optional>` 并开启异常的纯 Host 编译单元。定义 `asc_stl_lib_disable_exceptions`、启用 freestanding、使用毕昇混合编译或在 AI Core SIMD、SIMT 中编译时均不提供该接口。

## 声明

```cpp
namespace asc::std {
using ::std::bad_optional_access;
}
```

## 约束说明

沿用宿主 `std::bad_optional_access`，可以按此类型或 `std::exception` 捕获。不要依赖 `what()` 的具体文本。

## 调用示例

配置为空时捕获异常并检查空状态。

```cpp
#include <asc/std/optional>

int main()
{
    asc::std::optional<int> limit;
    try {
        return limit.value();
    } catch (const asc::std::bad_optional_access& error) {
        return error.what() != nullptr && !limit.has_value() ? 0 : 1;
    }
}
```

## 关联API

- [`optional::value`](optional_value.md)
- [`optional`](optional.md)
- [本头文件的接口列表](asc_std_optional.md)
