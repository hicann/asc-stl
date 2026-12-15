# `asc::extent3d::try_count`

## 产品支持情况

C++17 / C++20。

## 功能说明

计算 x × y × z。若可用 unsigned long long 表示则写入 output 并返回 true，溢出时返回 false 并保留 output。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
constexpr bool try_count(unsigned long long& output) const noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `output` | 接收结果的输出对象。 |

## 返回值说明

计算 x × y × z。若可用 unsigned long long 表示则写入 output 并返回 true，溢出时返回 false 并保留 output。

## 约束说明

`try_count(output)` 将三个轴的长度相乘。乘积能用 `unsigned long long` 表示时，写入 `output` 并返回 `true`（任一轴为 0 时写入 0）。乘积溢出时返回 `false`，保留 `output` 原值。

## 调用示例

将三维张量作为连续数组做偏置加法。核函数先检查元素总数能否用 64 位无符号整数表示，再由线程分担计算。

```cpp
#include <asc/hierarchy>

__global__ void add_bias(const float* input, float* output, asc::extent3d shape, float bias)
{
    unsigned long long count;
    if (!shape.try_count(count)) {
        return;
    }
    for (auto i = asc::grid_thread_rank(); i < count; i += asc::grid_thread_count()) {
        output[i] = input[i] + bias;
    }
}
```

[完整场景](../dimensions.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/dimensions.h)
- [三维尺寸与坐标](../dimensions.md)
