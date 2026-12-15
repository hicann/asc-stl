# 三维尺寸与坐标

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/hierarchy>`。`extent3d` 表示尺寸，默认值 (1, 1, 1) 表示每轴长度为 1。`index3d` 表示从零开始的坐标，默认值 (0, 0, 0) 是原点。

## 接口原型

```cpp
namespace asc {
struct extent3d {
    unsigned int x = 1, y = 1, z = 1;
    constexpr bool operator==(extent3d other) const noexcept;
    constexpr bool operator!=(extent3d other) const noexcept;
    constexpr bool try_count(unsigned long long& output) const noexcept;
};
struct index3d {
    unsigned int x = 0, y = 0, z = 0;
    constexpr bool operator==(index3d other) const noexcept;
    constexpr bool operator!=(index3d other) const noexcept;
};
struct launch_dimensions { extent3d block{}; extent3d grid{}; };
inline constexpr unsigned int warp_size = 32;
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| x、y、z | 依次为三个轴的长度或坐标。 |
| block、grid | `block` 为每块在各轴上的线程数，`grid` 为网格在各轴上的块数。 |
| output | 接收三个轴长度的乘积。 |

## 返回值说明

两个尺寸（或两个坐标）的 x、y、z 分别相等时，`==` 返回 `true`。例如 (2, 3, 1) 和 (3, 2, 1) 的乘积相同，尺寸仍不相等。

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

**预期结果**　shape 为 {3, 2, 1}、bias 为 1、输入为 0 到 5 时，输出为 1 到 6。任一轴长度为零时不访问内存。

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`extent3d`](api/extent3d.md)
- [`index3d`](api/index3d.md)
- [`launch_dimensions`](api/launch_dimensions.md)
- [`warp_size`](../warp_size.md)
