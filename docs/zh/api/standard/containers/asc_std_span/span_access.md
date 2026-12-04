# asc::std::span 的元素访问、容量与迭代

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

视图保存连续元素的位置。下面的成员均可通过 const 视图调用。

## 声明

```cpp
constexpr pointer data() const noexcept;
constexpr reference front() const noexcept;
constexpr reference back() const noexcept;
constexpr reference operator[](size_type index) const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type size_bytes() const noexcept;
constexpr bool empty() const noexcept;
constexpr iterator begin() const noexcept;
constexpr iterator end() const noexcept;
constexpr reverse_iterator rbegin() const noexcept;
constexpr reverse_iterator rend() const noexcept;
```

## 约束说明

front() 和 back() 要求至少一个元素，operator[] 要求 index < size()。end()、rend() 是结束标记。设备端不会进行边界检查；调用方负责保证范围有效。

## 调用示例

单核调用时，`out` 至少容纳 11 个 `int`。同一个数组由可写和只读两个视图共享。中间元素改为 11，两种访问方向和空切片均可通过无符号大小或指针关系检查。 最后一个判断在两种视图上核对首尾位置、字节数、正反向迭代和空视图。预期写入 `[1, 3, 11, 7, 3, 1, 0, 3, 7, 1, 1]`。

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_span_access(__gm__ int* out)
{
    int a[] = {3, 5, 7};
    const s::span<int, 3> fixed(a);
    const s::span<const int> read(fixed);
    fixed[1] = 11;
    out[0] = read.data() == a;
    out[1] = read.front();
    out[2] = read[1];
    out[3] = read.back();
    out[4] = static_cast<int>(fixed.size());
    out[5] = read.size_bytes() == 3 * sizeof(int);
    out[6] = fixed.empty();
    out[7] = static_cast<int>(fixed.end() - fixed.begin());
    out[8] = *read.rbegin();
    out[9] = read.rend().base() == read.begin();
    out[10] = fixed.first(0).empty() && fixed.data() == a && fixed.front() == 3 && fixed.back() == 7
        && fixed.size_bytes() == sizeof(a) && *fixed.rbegin() == 7 && fixed.rend().base() == a
        && !read.empty() && read.size() == 3 && read.end() - read.begin() == 3;
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
