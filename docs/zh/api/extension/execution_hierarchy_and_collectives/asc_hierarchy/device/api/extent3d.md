# `asc::extent3d`

## 产品支持情况

C++17 / C++20。

## 功能说明

以三个无符号分量描述形状。各分量默认是 1，可用 try_count 检查元素总数是否溢出。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
struct extent3d { unsigned int x = 1, y = 1, z = 1; /* comparisons and try_count */ };
```

## 约束说明

坐标从零开始，形状分量表示元素数。使用 extent3d::try_count 计算可能溢出的维度乘积。

## 调用示例

```cpp
#include <asc/hierarchy>

bool tile_fits(asc::extent3d tile, unsigned long long capacity)
{
    unsigned long long count;
    return tile.try_count(count) && count <= capacity;
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [三维尺寸与坐标](../dimensions.md)
- [extent3d::try_count](extent3d_try_count.md)

## 成员

- [`operator==`](../../extent3d_operator_equal.md)
- [`operator!=`](../../extent3d_operator_not_equal.md)
- [`try_count`](extent3d_try_count.md)
- [`x`](../../extent3d_x.md)
- [`y`](../../extent3d_y.md)
- [`z`](../../extent3d_z.md)
