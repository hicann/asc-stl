# asc::level_dimensions::extents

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

保存由模板参数 `Level` 指定的那一层的三维尺寸。

## 声明

所属类型：[`asc::level_dimensions`](level_dimensions.md)。

```cpp
asc::extent3d extents;
```

## 约束说明

`Level` 为 `grid_level` 时按块计数，为 `block_level` 时按线程计数。

## 调用示例

用两个线程块处理连续数组，每块按 32 × 1 × 1 启动。每个线程从所属块的起始偏移定位一个元素。

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const asc::level_dimensions<asc::block_level> tile{{32, 1, 1}};
    const auto i = blockIdx.x * (tile.extents.x) + threadIdx.x;
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**预期结果**　输入为 0 到 59、count 为 60 时，输出为 0、2、…、118。尾部四个线程跳过访存。

## 关联API

- [`asc::level_dimensions`](level_dimensions.md)
- [本头文件的接口列表](asc_hierarchy.md)
