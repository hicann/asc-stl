# asc::std::optional::value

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

读取或修改 `optional<T>` 保存的值，访问前检查对象是否有值。

从 C++17 起，支持具备系统头 `<optional>` 并开启异常的纯 Host 编译单元。定义 `asc_stl_lib_disable_exceptions`、启用 freestanding、使用毕昇混合编译或在 AI Core SIMD、SIMT 中编译时均不提供该接口。

## 函数原型

下列声明位于 `optional` 类内。

```cpp
constexpr T& value() &;
constexpr const T& value() const&;
constexpr T&& value() &&;
constexpr const T&& value() const&&;
```

## 参数说明

无参数。

## 返回值说明

成功时返回所存值的引用，保留调用对象的常量限定和左值或右值类别。

## 约束说明

无值时抛出 `asc::std::bad_optional_access`。仅适用于值类型，借用引用特化 `optional<T&>` 保留原接口。右值调用本身不会清空对象。

## 调用示例

通过返回的引用更新批量大小，再从只读对象读取。

```cpp
#include <asc/std/optional>

int main()
{
    asc::std::optional<int> batch(8);
    batch.value() *= 2;
    const auto& config = batch;
    return config.value() == 16 ? 0 : 1;
}
```

## 关联API

- [`optional`](optional.md)
- [`bad_optional_access`](bad_optional_access.md)
- [本头文件的接口列表](asc_std_optional.md)
