# asc::std::basic_string_view::substr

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

从视图中截取一个子视图，保留对原字符存储的引用。

## 函数原型

以下为 `basic_string_view` 的成员声明。

```cpp
[[nodiscard]] constexpr basic_string_view substr(size_type position = 0, size_type count = npos) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `position` | 输入 | 从 0 开始的起始位置，默认为 0。 |
| `count` | 输入 | 请求的码元数，默认值 `npos` 表示取到视图末尾。 |

## 返回值说明

返回长度为 `min(count, size() - position)` 的子视图。若 `position == size()`，则返回空视图。

## 约束说明

- 此接口从 C++17 起仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和混合编译单元均不提供此接口。
- 若 `position > size()`，则抛出 `std::out_of_range`。
- 子视图不延长底层字符存储的生命周期。使用子视图期间，存储须保持有效。

## 调用示例

取出等号后的值，核对起始地址，再从末尾截取空视图。

```cpp
#include <asc/std/string_view>

int main()
{
    const asc::std::string_view text("rows=64");
    const auto value = text.substr(5);
    return value == "64" && value.data() == text.data() + 5 && text.substr(text.size()).empty() ? 0 : 1;
}
```

## 关联API

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::copy`](basic_string_view_copy.md)
- [`basic_string_view::compare`](basic_string_view_compare.md)
- [本头文件的接口列表](asc_std_string_view.md)
