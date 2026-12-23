# `asc::rounding_mode`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

选择浮点收窄的舍入方向。头文件为 `<asc/numeric_types>`。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
enum class rounding_mode {
    nearest_even = 0, toward_zero = 1, toward_positive = 2, toward_negative = 3
};
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `nearest_even` | 就近舍入，中点选最低有效位为偶数的邻值。默认策略。 |
| `toward_zero` | 向零舍入，丢弃超出精度的部分。 |
| `toward_positive` | 向正无穷舍入。对负数取不小于输入的最近值。 |
| `toward_negative` | 向负无穷舍入。对正数取不大于输入的最近值。 |

## 返回值说明

这是 `numeric_convert` 的第二个模板参数，在能力查询中排第三。`0x1.002p0f` 位于两个 FP16 值正中。就近取偶和向零得到 `0x3c00`，向正无穷得到 `0x3c01`，向负无穷得到 `0x3c00`。

## 约束说明

实验版收窄至 FP16、BF16 支持四个方向。E8M0 支持就近取偶、向零和向正无穷。其余转换使用默认的就近取偶。

## 调用示例

为每个有限样本分别写出 FP16 下界与上界。两个输出缓冲区各有 `count` 项。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void round_bounds(const float* src, asc::std::uint16_t* lower,
    asc::std::uint16_t* upper, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using r = asc::rounding_mode;
    lower[i] = asc::to_bits(asc::numeric_convert<asc::float16, r::toward_negative>(src[i]));
    upper[i] = asc::to_bits(asc::numeric_convert<asc::float16, r::toward_positive>(src[i]));
}
```

## 关联 API

[`saturation_mode`](saturation_mode.md) · [`numeric_convert`](numeric_convert.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
