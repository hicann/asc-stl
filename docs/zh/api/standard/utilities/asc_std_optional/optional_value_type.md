# asc::std::optional::value_type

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

头文件路径为：`<asc/std/optional>`。

`asc::std::optional::value_type`标识元素或结果的值类型。

标准语义参考：[cppreference `optional`](https://en.cppreference.com/w/cpp/header/optional)。

## 声明

所属类型：[`asc::std::optional`](optional.md)。

```cpp
// asc::std::optional 类内的声明节选；模板形参和其他成员由所属类提供。
using value_type = T;
```

## 约束说明

- T必须是普通的非引用对象类型。
- Host遵循有效的C++17操作。
- Device侧构造、赋值、调用和交换所依赖的操作必须不抛出异常。

## 调用示例

### SIMT · 为后续容量计算选择载荷类型

按 optional 的 value_type 保存元素数，缺失时存零。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[4],[0]]`。

```cpp
#include <asc/std/optional>
#include <asc/std/cstddef>

__global__ void tile_optional_value_type(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    asc::std::optional<int> extent;
    if (raw >= 0) {
        extent.emplace(raw);
    }
    const asc::std::optional<int>::value_type elements = extent.value_or(0);
    output[i] = elements;
}
```

## 关联API

- [`asc::std::optional`](optional.md)
- [本头文件的接口列表](asc_std_optional.md)
