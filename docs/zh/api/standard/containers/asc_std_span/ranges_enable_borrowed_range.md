# asc::std::ranges::enable_borrowed_range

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

`span` 被登记为借用范围，所以销毁视图对象本身不会使从它取得的迭代器失效；底层数组仍须存活。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 声明

```cpp
namespace asc::std::ranges {
template<class T, size_t Extent>
inline constexpr bool enable_borrowed_range<asc::std::span<T, Extent>> = true;
} // namespace asc::std::ranges
```

## 约束说明

模板参数 `T` 是元素类型。`Extent` 可取固定元素个数或 `dynamic_extent`。在本库中，C++17 和 C++20 均可查询这一布尔常量。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。固定长度和动态长度的 span 都登记为可借用范围，拥有元素的 array 没有这项登记。临时 span 在取出指针后就销毁，此处 data 仍存活，故通过 kept[1] 可以把原数组第二项改成 −3。预期写入 `[1, 1, 0, -3]`。

```cpp
#include <asc/std/span>
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_ranges_enable_borrowed_range(__gm__ int* out)
{
    using s::ranges::enable_borrowed_range;
    out[0] = enable_borrowed_range<s::span<int, 0>>;
    out[1] = enable_borrowed_range<s::span<const int>>;
    out[2] = enable_borrowed_range<s::array<int, 2>>;
    int data[] = {4, 8};
    int* kept = s::span<int, 2>(data).begin();
    kept[1] = -3;
    out[3] = data[1];
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
