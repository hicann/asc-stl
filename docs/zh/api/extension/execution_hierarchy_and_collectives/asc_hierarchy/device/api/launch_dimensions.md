# `asc::launch_dimensions`

## 产品支持情况

C++17 / C++20。

## 功能说明

保存启动使用的线程块形状 block 和网格形状 grid。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
struct launch_dimensions { extent3d block{}; extent3d grid{}; };
```

## 约束说明

坐标从零开始，形状分量表示元素数。使用 extent3d::try_count 计算可能溢出的维度乘积。

## 调用示例

```cpp
#include <asc/hierarchy>

asc::launch_dimensions image_launch(unsigned width, unsigned height)
{
    return {{16, 8, 1}, {width / 16 + (width % 16 != 0), height / 8 + (height % 8 != 0), 1}};
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [三维尺寸与坐标](../dimensions.md)

## 成员

- [`block`](../../launch_dimensions_block.md)
- [`grid`](../../launch_dimensions_grid.md)
