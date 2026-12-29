# asc::std::basic_string_view::at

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

头文件为 `<asc/std/string_view>`。

检查位置后读取视图中的一个码元。

## 函数原型

以下为 `basic_string_view` 的成员声明。

```cpp
[[nodiscard]] constexpr const_reference at(size_type position) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `position` | 输入 | 从 0 开始的码元下标。 |

## 返回值说明

返回所选码元的常量引用，不复制字符。

## 约束说明

- 此接口从 C++17 起仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和混合编译单元均不提供此接口。
- 若 `position >= size()`，则抛出 `std::out_of_range`。即使底层字符序列以空字符结尾，也不能用 `at(size())` 读取视图外的结束符。
- 使用返回的引用期间，底层字符存储须保持有效。

## 调用示例

用显式长度保留中间的空字符，读取最后一个码元并检查其地址。

```cpp
#include <asc/std/string_view>
#include <stdexcept>

int main()
{
    const char tag[] = {'A', '\0', 'B'};
    const asc::std::string_view view(tag, 3);
    try {
        return view.at(view.size()) == 'B' ? 1 : 2;
    } catch (const std::out_of_range&) {
        return view.at(1) == '\0' && &view.at(2) == &tag[2] ? 0 : 3;
    }
}
```

## 关联API

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::substr`](basic_string_view_substr.md)
- [本头文件的接口列表](asc_std_string_view.md)
