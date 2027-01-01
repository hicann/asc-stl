# asc::std::expected::value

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

头文件为 `<asc/std/expected>`。

从 `expected<Value, Error>` 读取成功值。处于错误状态时，异常保存错误对象。

从 C++17 起，支持具备系统头 `<exception>` 并开启异常的纯 Host 编译单元。定义 `asc_stl_lib_disable_exceptions`、启用 freestanding、使用毕昇混合编译或在 AI Core SIMD、SIMT 中编译时均不提供该接口。

## 函数原型

下列声明位于 `expected` 类内。

```cpp
constexpr Value& value() &;
constexpr const Value& value() const&;
constexpr Value&& value() &&;
constexpr const Value&& value() const&&;
```

## 参数说明

无参数。

## 返回值说明

成功时返回所存值的引用，保留调用对象的常量限定和左值或右值类别。

## 约束说明

要求 `Value` 非 `void` 且 `Error` 可复制构造。仅可移动的错误类型即使在成功状态下也不能调用 `value()`。左值将错误复制到 `bad_expected_access<Error>`。右值还要求能用对应的 `Error&&` 或 `const Error&&` 构造错误对象，移动后的错误值可能改变。错误对象构造抛出的异常继续传播。

## 调用示例

先修改成功值，再检查错误分支保留的错误码。

```cpp
#include <asc/std/expected>

int main()
{
    using Size = asc::std::expected<int, int>;
    Size width(16);
    width.value() += 8;
    const Size invalid(asc::std::unexpect, -3);
    try {
        return invalid.value();
    } catch (const asc::std::bad_expected_access<int>& error) {
        return width.value() == 24 && error.error() == -3 ? 0 : 1;
    }
}
```

## 关联API

- [`expected`](expected.md)
- [`bad_expected_access`](bad_expected_access.md)
- [本头文件的接口列表](asc_std_expected.md)
