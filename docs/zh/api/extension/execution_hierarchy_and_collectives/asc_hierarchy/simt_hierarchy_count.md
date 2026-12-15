# asc::simt_hierarchy::count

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

头文件为 `<asc/hierarchy>`。

按指定层级计算网格中的块数或每块的线程数。

## 函数原型

所属类型：[`asc::simt_hierarchy`](simt_hierarchy.md)。

### 原型1

```cpp
constexpr unsigned long long count(asc::block_level) const noexcept;
```

### 原型2

```cpp
constexpr unsigned long long count(asc::grid_level) const noexcept;
```

## 参数说明

传入 `asc::block` 查询一个线程块，传入 `asc::grid` 查询整个网格。

## 返回值说明

`asc::block` 返回每块的线程总数，`asc::grid` 返回网格中的线程块总数。两者的类型均为 `unsigned long long`。

## 约束说明

计算元素总数时，三个轴的乘积须能用 `unsigned long long` 表示。

## 调用示例

用两个线程块处理连续数组，每块按 32 × 1 × 1 启动。每个线程从所属块的起始偏移定位一个元素。

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const auto shape = asc::make_hierarchy(asc::grid_dims<2>(), asc::block_dims<32>());
    const auto i = blockIdx.x * (shape.count(asc::block)) + threadIdx.x;
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**预期结果**　输入为 0 到 59、count 为 60 时，输出为 0、2、…、118。尾部四个线程跳过访存。

## 关联API

- [`asc::simt_hierarchy`](simt_hierarchy.md)
- [本头文件的接口列表](asc_hierarchy.md)
