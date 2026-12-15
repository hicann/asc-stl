# `asc::index3d`

## 产品支持情况

C++17 / C++20。

## 功能说明

以 x、y、z 保存三维坐标，三个分量默认均为零。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
struct index3d { unsigned int x = 0, y = 0, z = 0; /* comparison operators */ };
```

## 约束说明

坐标从零开始，形状分量表示元素数。使用 extent3d::try_count 计算可能溢出的维度乘积。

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

## 成员

- [`operator==`](index3d_operator_equal.md)
- [`operator!=`](index3d_operator_not_equal.md)
- [`x`](index3d_x.md)
- [`y`](index3d_y.md)
- [`z`](index3d_z.md)
