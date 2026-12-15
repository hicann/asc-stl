# asc::block_dims（函数）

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

用三个轴的尺寸描述一个线程块。

## 函数原型

```cpp
namespace asc {
constexpr asc::level_dimensions<asc::block_level> block_dims(asc::extent3d extents) noexcept;
} // namespace asc
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `extents` | 输入 | x、y、z 三个轴上的线程数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::level_dimensions<asc::block_level>` | 成员 `extents` 保存每个线程块在三个轴上的线程数。 |

## 约束说明

传入的是 `extent3d` 值。用于启动核函数时，三个轴都须大于 0。

## 调用示例

用两个线程块处理连续数组，每块按 32 × 1 × 1 启动。每个线程从所属块的起始偏移定位一个元素。

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const auto shape = asc::make_hierarchy(asc::grid_dims<2>(), asc::block_dims(asc::extent3d{32, 1, 1}));
    const auto i = blockIdx.x * (shape.count(asc::block)) + threadIdx.x;
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**预期结果**　输入为 0 到 59、count 为 60 时，输出为 0、2、…、118。尾部四个线程跳过访存。

## 关联API

- [本头文件的接口列表](asc_hierarchy.md)
