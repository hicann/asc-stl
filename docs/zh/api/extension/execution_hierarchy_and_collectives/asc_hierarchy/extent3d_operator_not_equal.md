# asc::extent3d::`operator!=`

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

`asc::extent3d::operator!=`比较两个三维范围是否至少有一个维度不同。

## 函数原型

所属类型：[`asc::extent3d`](extent3d.md)。

```cpp
constexpr bool operator!=(asc::extent3d other) const noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 比较的另一操作数；本次比较不修改对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 任一对应分量不相等时为 `true`。 |

## 约束说明

比较的是形状。例如 (2, 3, 1) 和 (3, 2, 1) 的乘积相同，`!=` 仍返回 `true`。

## 调用示例

用两个线程块处理连续数组，每块按 8 × 4 × 1 启动。每个线程从所属块的起始偏移定位一个元素。

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const asc::extent3d tile{8, 4, 1};
    const asc::extent3d actual{blockDim.x, blockDim.y, blockDim.z};
    if (actual != tile) {
        return;
    }
    const auto i = blockIdx.x * (tile.count()) + threadIdx.x + tile.x * (threadIdx.y + tile.y * threadIdx.z);
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**预期结果**　输入为 0 到 59、count 为 60 时，输出为 0、2、…、118。尾部四个线程跳过访存。

## 关联API

- [`asc::extent3d`](extent3d.md)
- [本头文件的接口列表](asc_hierarchy.md)
