# `asc::rounded_cast`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

按指定舍入模式转换标量。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class To, rounding_mode R = rounding_mode::nearest_even, class From>
To rounded_cast(From value) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `value` | 该位置的值，或用于广播、转换的标量。 |

## 返回值说明

返回 To 类型的标量。浮点转整数前，舍入结果必须在 To 可表示范围内。

## 约束说明

`rounded_cast<To>(value)` 默认舍入到最近偶数，例如 2.5 和 3.5 转为整数分别得到 2 和 4。`R` 仅在浮点转整数时选择舍入方式。定向舍入调用 CANN 的单精度 SIMT 数学函数，使用 `float` 输入以保留源精度。调用方须保证输入有限且舍入或截断后的值能由目标整数表示；NaN、无穷和越界输入没有饱和或错误返回。寄存器与 UB 的 `vector_cast` 均默认 `nearest_even`、`none`（不饱和）。

## 调用示例

对每个非负浮点坐标向上取整，得到线性插值时右侧样本的整数位置。输入坐标已限制在有效采样区间，取整结果能用 int 表示。例如 [0,1.25,2.75] 得到 [0,2,3]。

```cpp
#include <asc/numeric>

__global__ void right_sample(const float* position, int* index, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) index[i] = asc::rounded_cast<int, asc::rounding_mode::toward_positive>(position[i]);
}
```

[完整场景](../../../../../../guide/experimental/numeric.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/cast.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
