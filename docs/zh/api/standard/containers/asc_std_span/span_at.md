# asc::std::span::at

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

头文件为 `<asc/std/span>`。

检查下标后返回底层序列中相应元素的引用。ASC-STL 在 C++17 和 C++20 下提供此迁移扩展，支持定长和动态长度的视图。

## 函数原型

以下为 `span` 的成员声明。

```cpp
[[nodiscard]] constexpr reference at(size_type index) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 从 0 开始的元素下标。 |

## 返回值说明

返回 `T&`。能否通过它修改元素取决于 `T`。通过 `const span<int>` 可修改原整数，通过 `span<const int>` 只能读取。

## 约束说明

- 此接口从 C++17 起仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和混合编译单元均不提供此接口。
- 若 `index >= size()`，则抛出 `std::out_of_range`。空视图没有有效下标。
- 使用返回的引用期间，底层元素须保持有效。

## 调用示例

通过定长视图写入样本，再用只读动态视图核对相同元素的值和地址。

```cpp
#include <asc/std/span>
#include <stdexcept>

int main()
{
    int samples[] = {4, 7, 9};
    const asc::std::span<int, 3> edit(samples);
    const asc::std::span<const int> read(samples);
    edit.at(1) = 8;
    try {
        edit.at(edit.size()) = 0;
    } catch (const std::out_of_range&) {
        return &read.at(1) == &samples[1] && samples[1] == 8 ? 0 : 1;
    }
    return 2;
}
```

## 关联API

- [`span`](span.md)
- [视图元素访问](span_access.md)
- [本头文件的接口列表](asc_std_span.md)
