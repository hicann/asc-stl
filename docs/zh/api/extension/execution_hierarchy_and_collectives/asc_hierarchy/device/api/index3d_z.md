# `asc::index3d::z`

## 产品支持情况

C++17 / C++20。

## 功能说明

该坐标在 z 轴上的零基下标。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
unsigned int z = 0;
```

## 约束说明

两个尺寸（或两个坐标）的 x、y、z 分别相等时，`==` 返回 `true`。例如 (2, 3, 1) 和 (3, 2, 1) 的乘积相同，尺寸仍不相等。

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

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [三维尺寸与坐标](../dimensions.md)
