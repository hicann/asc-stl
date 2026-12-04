# asc::std::array — `empty`, `size`, `max_size`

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

三个查询都由模板实参 Size 决定。size 和 max_size 均返回 size_type 类型的 Size，即使调用者尚未给元素逐一赋值。只有当 Size 为 0 时，empty 才返回 true。

## 声明

```cpp
constexpr bool empty() const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type max_size() const noexcept;
```

## 约束说明

当 Size > 0 时，最大有效下标是 size() - 1。Size 为 0 时没有有效下标。

## 调用示例

单个 AI Core 执行，out 指向全局内存中 6 个可写 int。前三项对应长度为 3 的数组，后三项对应零长度数组。布尔值 true 写为整数 1。预期输出为 `[0, 3, 3, 1, 0, 0]`。

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_capacity(__gm__ int* out)
{
    const s::array<int, 3> a{{0, 0, 0}};
    const s::array<int, 0> e{};
    out[0] = a.empty();
    out[1] = a.size();
    out[2] = a.max_size();
    out[3] = e.empty();
    out[4] = e.size();
    out[5] = e.max_size();
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
