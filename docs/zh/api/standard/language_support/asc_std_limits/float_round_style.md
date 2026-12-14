# asc::std::float_round_style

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

头文件路径为：`<asc/std/limits>`。

`asc::std::float_round_style`列出浮点运算采用的舍入类别。

标准语义参考：[cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits)。

## 声明

```cpp
namespace asc::std {
enum float_round_style {
    round_indeterminate = -1, round_toward_zero = 0, round_to_nearest = 1,
    round_toward_infinity = 2, round_toward_neg_infinity = 3
};
}
```

## 约束说明

- 这是含完整枚举值定义的非作用域枚举，枚举常量位于asc::std命名空间中。
- numeric_limits报告所查询类型的表示或舍入特征；枚举值本身不会改变硬件浮点状态。

## 调用示例

### SIMT 编程 · 检查一次舍入的误差

精度检查器收到 `count` 项已计算的非负绝对误差，单位为目标格式的 ULP（相邻可表示数之间的一个间隔）。本例针对正规范围内、按最近值作一次舍入的结果。用 `float_round_style` 在编译时核对目标类型的声明，再用 `round_error()` 作阈值，每个线程写一个超限标记。

```cpp
#include <asc/std/cstddef>
#include <asc/std/limits>

__global__ void check_rounding_error(const float* error_ulp, unsigned* failed, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::float_round_style style = asc::std::numeric_limits<float>::round_style;
    static_assert(style == asc::std::round_to_nearest, "this bound assumes rounding to nearest");
    failed[i] = error_ulp[i] > asc::std::numeric_limits<float>::round_error();
}
```

一维网格覆盖全部元素，输入和输出为各自独立的连续数组。输入 `[0, 0.25, 0.5, 0.75]` 时，阈值为 `0.5` ULP，输出 `[0, 0, 0, 1]`。使用前还须确认被检查的运算确实按最近值舍入。

## 关联API

- [本头文件的接口列表](asc_std_limits.md)
