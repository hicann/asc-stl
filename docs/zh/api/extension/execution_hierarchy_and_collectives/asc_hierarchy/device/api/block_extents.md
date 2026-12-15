# `asc::block_extents`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

返回每个线程块在 x、y、z 三个方向上的线程数。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
extent3d block_extents() noexcept;
```

## 参数说明

无。

## 返回值说明

返回每个线程块在 x、y、z 三个方向上的线程数。

## 约束说明

在当前 SIMT 启动内查询，x 是线性编号变化最快的轴。查询本身不进行线程同步。

## 调用示例

```cpp
#include <asc/hierarchy>

__global__ void add_image_bias(const float* src, float* dst, unsigned width, unsigned height, float bias)
{
    const asc::index3d tile = asc::block_index_3d();
    const auto block = asc::block_extents();
    const auto grid = asc::grid_extents();
    const auto local = asc::thread_index_3d();
    if (tile.z != 0 || local.z != 0) return;
    const unsigned x = tile.x * block.x + local.x;
    for (unsigned y = tile.y * block.y + local.y; x < width && y < height; y += grid.y * block.y) {
        const auto i = static_cast<unsigned long long>(y) * width + x;
        dst[i] = src[i] + bias;
    }
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/queries.h)
- [SIMT 线程、块、Warp 和子组编号](../threads.md)
