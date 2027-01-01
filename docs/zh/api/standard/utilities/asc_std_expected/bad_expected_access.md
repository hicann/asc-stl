# asc::std::bad_expected_access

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

`bad_expected_access<Error>` 拥有错误对象。`error()` 按异常对象的常量限定和值类别返回所存错误的引用。

从 C++17 起，支持具备系统头 `<exception>` 并开启异常的纯 Host 编译单元。定义 `asc_stl_lib_disable_exceptions`、启用 freestanding、使用毕昇混合编译或在 AI Core SIMD、SIMT 中编译时均不提供该接口。

## 声明

```cpp
namespace asc::std {
template <class Error> class bad_expected_access;
template <> class bad_expected_access<void> : public ::std::exception {
protected:
    bad_expected_access() noexcept;
    bad_expected_access(const bad_expected_access&);
    bad_expected_access(bad_expected_access&&);
    bad_expected_access& operator=(const bad_expected_access&);
    bad_expected_access& operator=(bad_expected_access&&);
    ~bad_expected_access() override;
public:
    const char* what() const noexcept override;
};
template <class Error> class bad_expected_access : public bad_expected_access<void> {
public:
    explicit bad_expected_access(Error error);
    const char* what() const noexcept override;
    Error& error() & noexcept;
    const Error& error() const& noexcept;
    Error&& error() && noexcept;
    const Error&& error() const&& noexcept;
};
}
```

## 约束说明

`bad_expected_access<void>` 是继承自 `std::exception` 的异常基类。其构造、赋值与析构均受保护。可用常量引用捕获所有错误类型的异常。`what()` 返回以零结尾的说明，具体文本由实现决定。错误引用只在异常对象存活期间有效。该基类不表示支持 `expected<void, Error>`。

## 调用示例

在保留具体错误码的同时，通过公共基类查询错误说明。

```cpp
#include <asc/std/expected>

int main()
{
    const asc::std::expected<int, int> result(asc::std::unexpect, 37);
    try {
        return result.value();
    } catch (const asc::std::bad_expected_access<int>& error) {
        const asc::std::bad_expected_access<void>& base = error;
        return error.error() == 37 && base.what() != nullptr ? 0 : 1;
    }
}
```

## 关联API

- [`expected::value`](expected_value.md)
- [`expected`](expected.md)
- [本头文件的接口列表](asc_std_expected.md)
