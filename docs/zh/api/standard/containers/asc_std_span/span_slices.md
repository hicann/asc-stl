# asc::std::span::first, last, subspan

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

first 返回前缀、last 返回后缀、subspan 自给定偏移开始。三者产生视图，继续使用原元素存储。

## 声明

```cpp
template<size_t Count> constexpr span<T, Count> first() const noexcept;
constexpr span<T, dynamic_extent> first(size_type count) const noexcept;
template<size_t Count> constexpr span<T, Count> last() const noexcept;
constexpr span<T, dynamic_extent> last(size_type count) const noexcept;
template<size_t Offset, size_t Count = dynamic_extent> constexpr auto subspan() const noexcept;
constexpr span<T, dynamic_extent> subspan(size_type offset, size_type count = dynamic_extent) const noexcept;
```

## 约束说明

Count 是元素数，Offset 是从首元素起的偏移。要求 offset ≤ size()；显式长度最多为 size()−offset。省略长度时取剩余整个后缀。模板 subspan 的静态长度为显式 Count；若省略 Count 且来源长度 N 固定，结果长度为 N−Offset；若两者均动态则结果长度也动态。设备上须在调用前检查运行时边界。

## 调用示例

单核调用时，`out` 至少容纳 11 个 `int`。输入为四个 int。分别验证模板和运行时前缀、后缀、中间段，检查省略长度时的静态类型和末尾空段。通过中间段写入 −4 会更新原数组。 两种长度的视图都取其前两个、后两个元素及中间两项，结果相同。预期写入 `[4, 4, 6, 6, 6, 6, 1, 1, 1, 1, -4]`。

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_span_slices(__gm__ int* out)
{
    int a[] = {2, 4, 6, 8};
    s::span<int, 4> f(a);
    s::span<int> d(f);
    out[0] = f.first<2>().back();
    out[1] = d.first(2).back();
    out[2] = d.last<2>().front();
    out[3] = f.last(2).front();
    out[4] = f.subspan<1, 2>().back();
    out[5] = d.subspan(1, 2).back();
    out[6] = decltype(f.subspan<1>())::extent == 3;
    out[7] = decltype(d.subspan<1>())::extent == s::dynamic_extent;
    out[8] = decltype(d.subspan<1, 2>())::extent == 2;
    out[9] = d.subspan(d.size()).empty() && f.subspan<4, 0>().empty()
        && d.first<2>().back() == 4 && f.first(2).back() == 4
        && f.last<2>().front() == 6 && d.last(2).front() == 6
        && d.subspan<1, 2>().back() == 6 && f.subspan(1, 2).back() == 6;
    auto middle = d.subspan(1, 2);
    middle.front() = -4;
    out[10] = a[1];
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
