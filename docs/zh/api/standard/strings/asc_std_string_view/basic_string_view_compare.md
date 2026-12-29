# asc::std::basic_string_view::compare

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

按字典序比较两个码元序列。先用 `Traits::compare` 比较共同长度内的码元。如果这一段相同，较短的序列排在前面。

## 函数原型

以下为 `basic_string_view` 的成员声明。

比较两个完整视图。此重载可用于 Host、AI Core SIMD 和 AI Core SIMT。

```cpp
constexpr int compare(basic_string_view other) const noexcept;
```

将当前视图的一段与整个 `other` 比较。以下四个重载仅供开启异常的纯 Host 编译单元使用。

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, basic_string_view other) const;
```

分别指定两个视图的比较区间。

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, basic_string_view other,
                                    size_type other_position, size_type other_count) const;
```

与空字符结尾的字符串比较。

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, const Character* text) const;
```

与指定长度的码元序列比较。

```cpp
[[nodiscard]] constexpr int compare(size_type position, size_type count, const Character* text,
                                    size_type other_count) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `position` | 输入 | 当前视图中从 0 开始的起始位置。 |
| `count` | 输入 | 从当前视图中选取的最大码元数。 |
| `other` | 输入 | 参与比较的另一个视图。 |
| `other_position` | 输入 | 在 `other` 中从 0 开始的起始位置。 |
| `text` | 输入 | 指向可读字符序列的指针。省略 `other_count` 时，序列须以空字符结尾。 |
| `other_count` | 输入 | 对 `other` 表示选取的最大码元数。对 `text` 表示确切的可读码元数，包含区间内的空字符。 |

## 返回值说明

若左侧序列排在右侧之前、与其相同或排在其之后，则分别返回负数、零或正数。只根据返回值的符号判断顺序。

## 约束说明

- 带位置的重载从 C++17 起仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和混合编译单元均不提供带位置的重载。
- 若 `position > size()` 或 `other_position > other.size()`，则抛出 `std::out_of_range`。起始位置等于视图长度时，选取空区间。
- 视图中的选取范围按 [`substr`](basic_string_view_substr.md) 的规则截到末尾。传入指针和长度时，调用方须保证整个区间可读。

## 调用示例

将标签中的 `AB` 分别与视图、另一个标签的片段、字符串和不含结束符的缓冲区比较，四个结果均为零。

```cpp
#include <asc/std/string_view>

int main()
{
    const asc::std::string_view tag("id=AB");
    const asc::std::string_view field("AB");
    const asc::std::string_view other("AB-01");
    const char raw[2] = {'A', 'B'};
    const bool match = tag.compare(3, 2, field) == 0 && tag.compare(3, 2, other, 0, 2) == 0 &&
        tag.compare(3, 2, "AB") == 0 && tag.compare(3, 2, raw, 2) == 0;
    return match && tag.compare(field) > 0 ? 0 : 1;
}
```

## 关联API

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::substr`](basic_string_view_substr.md)
- [`char_traits`](char_traits.md)
- [本头文件的接口列表](asc_std_string_view.md)
