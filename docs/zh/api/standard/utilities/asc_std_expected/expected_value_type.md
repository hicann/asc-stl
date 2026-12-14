# asc::std::expected::value_type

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

头文件路径为：`<asc/std/expected>`。

`asc::std::expected::value_type`标识元素或结果的值类型。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 声明

所属类型：[`asc::std::expected`](expected.md)。

```cpp
// asc::std::expected 类内的声明节选；模板形参和其他成员由所属类提供。
using value_type = Value;
```

## 约束说明

- 所属expected<Value, Error>要求有效的非void值类型和错误对象类型；当前操作还须满足本页原型、参数和状态要求。

## 调用示例

### SIMT · 按返回类型计算可用空间

用 value_type 保存可用长度，失败时采用零容量。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[4],[0]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_value_type(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    const Extent::value_type available = extent.value_or(0);
    output[i] = available;
}
```

## 关联API

- [`asc::std::expected`](expected.md)
- [本头文件的接口列表](asc_std_expected.md)
