# `asc::index3d::operator!=`

## 产品支持情况

C++17 / C++20。

## 功能说明

判断是否至少有一个轴的坐标不同。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
constexpr bool operator!=(index3d other) const noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `other` | 用于比较的另一个对象。 |

## 返回值说明

判断是否至少有一个轴的坐标不同。

## 约束说明

坐标从零开始，形状分量表示元素数。使用 extent3d::try_count 计算可能溢出的维度乘积。

## 调用示例

```cpp
#include <asc/hierarchy>

__global__ void record_tile(const float* src, float* output, asc::index3d selected)
{
    const auto block = asc::block_index_3d();
    if (block != selected && asc::thread_index() == 0)
        output[asc::block_index()] = src[asc::block_index()];
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [三维尺寸与坐标](../dimensions.md)
