# asc::std::ranges::enable_view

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

头文件路径为：`<asc/std/span>`。

固定长度和动态长度的 `span` 都被登记为视图。复制视图只复制指针及长度信息，不复制元素。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 声明

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_view<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## 约束说明

模板参数 `T` 是元素类型。`Extent` 可取固定元素个数或 `dynamic_extent`。在本库中，C++17 和 C++20 均可查询这一布尔常量。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。固定长度与动态长度的 span 均登记为视图，拥有元素的 array 未登记。复制 span 只复制视图的描述信息；从副本写入 9，原视图与数组同时读到 9。预期写入 `[1, 1, 0, 9, 9]`。

```cpp
#include <asc/std/span>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_ranges_enable_view(__gm__ int* out)
{
    using s::ranges::enable_view;
    out[0] = enable_view<s::span<int, 0>>;
    out[1] = enable_view<s::span<const int>>;
    out[2] = enable_view<s::array<int, 2>>;
    int data[] = {1, 2};
    s::span<int> view(data);
    auto copy = view;
    copy.back() = 9;
    out[3] = view.back();
    out[4] = data[1];
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
