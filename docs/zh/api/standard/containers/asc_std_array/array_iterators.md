# asc::std::array — `begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`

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

正向遍历从首元素开始，end 和 cend 是尾元素之后的位置。反向遍历从尾元素开始，越过首元素后到达反向终点。以 c 开头的接口以及通过 const 数组调用的接口均提供只读访问。

## 声明

```cpp
constexpr iterator begin() noexcept;
constexpr const_iterator begin() const noexcept;
constexpr const_iterator cbegin() const noexcept;
constexpr iterator end() noexcept;
constexpr const_iterator end() const noexcept;
constexpr const_iterator cend() const noexcept;
constexpr reverse_iterator rbegin() noexcept;
constexpr const_reverse_iterator rbegin() const noexcept;
constexpr const_reverse_iterator crbegin() const noexcept;
constexpr reverse_iterator rend() noexcept;
constexpr const_reverse_iterator rend() const noexcept;
constexpr const_reverse_iterator crend() const noexcept;
```

## 约束说明

可沿遍历方向对非空数组的迭代器作差。空数组的每对起点和终点都相等，可直接比较；只有指向元素的迭代器才可以解引用。

## 调用示例

单个 AI Core 执行，out 指向全局内存中 8 个可写 int。通过可写的正向和反向起点分别把首尾元素改为 5 和 9。四次计算距离均得到 3。反向迭代器的 base() 分别对应正向范围的两个相反端点。零长度数组的四组范围均为空。预期输出为 `[5, 9, 3, 3, 3, 3, 1, 1]`。

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_iterators(__gm__ int* out)
{
    s::array<int, 3> values{{2, 4, 6}};
    const auto& read = values;
    *values.begin() = 5;
    *values.rbegin() = 9;
    out[0] = *read.cbegin();
    out[1] = *read.crbegin();
    out[2] = read.end() - read.begin();
    out[3] = values.cend() - values.cbegin();
    out[4] = read.rend() - read.rbegin();
    out[5] = values.crend() - values.crbegin();
    out[6] = values.rbegin().base() == values.end() && values.rend().base() == values.begin();
    s::array<int, 0> empty{};
    const auto& e = empty;
    out[7] = empty.begin() == empty.end() && e.cbegin() == e.cend() &&
             empty.rbegin() == empty.rend() && e.crbegin() == e.crend();
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
