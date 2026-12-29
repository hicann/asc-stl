# asc::std::basic_string_view::copy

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

把视图的一段码元复制到调用方提供的缓冲区。C++17 下的 `constexpr` 声明是迁移扩展。

## 函数原型

以下为 `basic_string_view` 的成员声明。

```cpp
constexpr size_type copy(Character* destination, size_type count, size_type position = 0) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 接收码元的可写缓冲区。 |
| `count` | 输入 | 最多复制的码元数。 |
| `position` | 输入 | 从 0 开始的起始位置，默认为 0。 |

## 返回值说明

返回实际复制的码元数 `min(count, size() - position)`。不会额外写入字符串结束符。

## 约束说明

- 此接口从 C++17 起仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和混合编译单元均不提供此接口。
- 若 `position > size()`，则抛出 `std::out_of_range`。从 `size()` 开始时复制 0 个码元。
- 目标缓冲区须能容纳实际复制的码元，源区间与目标区间不得重叠。复制遵循 `Traits::copy` 的语义。

## 调用示例

源视图从位置 3 起只剩两个码元。请求复制三个时，缓冲区的最后一个标记保持不变。

```cpp
#include <asc/std/string_view>

int main()
{
    const asc::std::string_view text("id=42");
    char digits[3] = {'?', '?', '!'};
    const auto copied = text.copy(digits, 3, 3);
    return copied == 2 && digits[0] == '4' && digits[1] == '2' && digits[2] == '!' ? 0 : 1;
}
```

## 关联API

- [`basic_string_view`](basic_string_view.md)
- [`basic_string_view::substr`](basic_string_view_substr.md)
- [本头文件的接口列表](asc_std_string_view.md)
