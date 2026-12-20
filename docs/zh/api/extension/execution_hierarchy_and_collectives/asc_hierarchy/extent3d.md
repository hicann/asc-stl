# asc::extent3d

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

保存三个轴的长度。

## 声明

```cpp
namespace asc {
struct extent3d {
    unsigned int x, y, z;
    constexpr extent3d(unsigned int x_value = 1, unsigned int y_value = 1,
                       unsigned int z_value = 1) noexcept;
    constexpr unsigned long long count() const noexcept;
    constexpr bool operator==(extent3d other) const noexcept;
    constexpr bool operator!=(extent3d other) const noexcept;
};
}  // namespace asc
```

## 约束说明

省略的轴取 1。`extent3d{}`、`extent3d{8}`、`extent3d{8,2}` 分别表示 (1,1,1)、(8,1,1)、(8,2,1)。判断相等时逐轴比较，所以 (2,3,1) 和 (3,2,1) 的元素数相同，形状不同。

`count()` 返回三个轴的乘积。调用方须保证乘积能用 `unsigned long long` 表示。开启断言时，`count()` 在乘以第三维之前检查乘积是否溢出。用于启动 kernel 时，调用方还须保证各轴非零且不超过设备上限。

## 调用示例

用两个线程块处理连续数组，每块按 8 × 4 × 1 启动。每个线程从所属块的起始偏移定位一个元素。

```cpp
#include <asc/hierarchy>

__global__ void scale_tiles(const float* input, float* output, unsigned count)
{
    const asc::extent3d tile{8, 4, 1};
    const auto i = blockIdx.x * (tile.count()) + threadIdx.x + tile.x * (threadIdx.y + tile.y * threadIdx.z);
    if (i < count) {
        output[i] = input[i] * 2.0f;
    }
}
```

**预期结果**　输入为 0 到 59、count 为 60 时，输出为 0、2、…、118。尾部四个线程跳过访存。

## 关联API

- [本头文件的接口列表](asc_hierarchy.md)
