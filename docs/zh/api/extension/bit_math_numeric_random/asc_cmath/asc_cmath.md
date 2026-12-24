# 头文件asc/cmath

## 使用方式

```cpp
#include <asc/cmath>
```

## 先决条件

整数计算保留数值返回类型。除数、指数、根号内的值和结果的可表示性由调用者保证。`sincos` 的两个输出须指向不同的可写对象。定义 `asc_stl_lib_enable_host_assertions` 或 `asc_stl_lib_enable_device_assertions` 可分别启用 Host 或 Device 检查。违反条件时终止执行。关闭检查仍须满足这些条件。整数函数的设备检查同时适用于 SIMD 标量代码、纯 SIMT 内核和通过 `asc_vf_call` 调用的 SIMT VF。

## 功能说明

提供精确整数数学及弧度正弦/余弦的组合计算。最低C++17，支持C++20。

## 实验接口

下表中的函数原型见各接口页面。原型使用 `asc` 命名空间，省略编译属性和模板启用条件。`UB / SIMD` 表示同时提供 UB 视图重载和带掩码的寄存器重载。UB 重载中的 `work` 是保留的工作区形参，当前实现可传 `{}`。

| 接口 | 调用方式 | 功能 |
| --- | --- | --- |
| [asc::abs](abs.md) | UB / SIMD | 逐元素计算绝对值 |
| [asc::acos](acos.md) | UB | 逐元素计算反余弦（弧度） |
| [asc::acosh](acosh.md) | UB | 逐元素计算反双曲余弦 |
| [asc::asin](asin.md) | UB | 逐元素计算反正弦（弧度） |
| [asc::asinh](asinh.md) | UB | 逐元素计算反双曲正弦 |
| [asc::atan](atan.md) | UB | 逐元素计算反正切（弧度） |
| [asc::atanh](atanh.md) | UB | 逐元素计算反双曲正切 |
| [asc::ceil](ceil.md) | UB / SIMD | 逐元素计算向正无穷取整 |
| [asc::cos](cos.md) | UB | 逐元素计算余弦（输入以弧度计） |
| [asc::cosh](cosh.md) | UB | 逐元素计算双曲余弦 |
| [asc::cyl_bessel_i0](cyl_bessel_i0.md) | UB | 逐元素计算第一类零阶修正贝塞尔函数 |
| [asc::erf](erf.md) | UB | 逐元素计算误差函数 |
| [asc::erfc](erfc.md) | UB | 逐元素计算互补误差函数 |
| [asc::exp](exp.md) | UB / SIMD | 逐元素计算自然指数 |
| [asc::floor](floor.md) | UB / SIMD | 逐元素计算向负无穷取整 |
| [asc::fractional_part](fractional_part.md) | UB | 逐元素计算带符号的小数部分 |
| [asc::lgamma](lgamma.md) | UB | 逐元素计算伽马函数绝对值的自然对数 |
| [asc::log](log.md) | UB / SIMD | 逐元素计算自然对数 |
| [asc::log10](log10.md) | UB / SIMD | 逐元素计算以十为底的对数 |
| [asc::log2](log2.md) | UB / SIMD | 逐元素计算以二为底的对数 |
| [asc::rint](rint.md) | UB / SIMD | 逐元素计算舍入到整数值 |
| [asc::round](round.md) | UB / SIMD | 逐元素计算舍入到最近整数，中点远离零 |
| [asc::sin](sin.md) | UB | 逐元素计算正弦（输入以弧度计） |
| [asc::sinh](sinh.md) | UB | 逐元素计算双曲正弦 |
| [asc::sqrt](sqrt.md) | UB / SIMD | 逐元素计算平方根 |
| [asc::tan](tan.md) | UB | 逐元素计算正切（输入以弧度计） |
| [asc::tanh](tanh.md) | UB | 逐元素计算双曲正切 |
| [asc::trunc](trunc.md) | UB / SIMD | 逐元素计算向零截断 |
| [asc::fma](fma.md) | UB / SIMD | 逐元素计算融合乘加 x × y + z |
| [asc::fmod](fmod.md) | UB | 逐元素计算浮点余数，商向零截断 |
| [asc::hypot](hypot.md) | UB | 逐元素计算二维向量的欧氏长度 |
| [asc::pow](pow.md) | UB | 逐元素计算以 x 为底、y 为指数的幂 |
| [asc::isfinite](isfinite.md) | UB | 逐元素计算有限值判断 |
| [asc::isinf](isinf.md) | UB | 逐元素计算无穷值判断 |
| [asc::isnan](isnan.md) | UB | 逐元素计算NaN 判断 |
| [asc::sincos（UB 重载）](sincos_ub.md) | UB | 逐元素计算正弦和余弦（输入以弧度计） |
| [asc::unsigned_abs](unsigned_abs.md) | 标量 | 以对应的无符号类型返回 x 的绝对值，最小有符号值也可表示 |
| [asc::round_down](round_down.md) | 标量 | 返回不大于 value 的最大整倍数，计算为 value 减去余数 |
| [asc::integer_log10](integer_log10.md) | 标量 | 对正整数返回十进制对数的下整，通过整数除以 10 计数 |
| [asc::ceil_integer_log10](ceil_integer_log10.md) | 标量 | 返回正整数十进制对数的上整 |
| [asc::mul_hi（有符号重载）](mul_hi_signed.md) | 标量 | 返回完整有符号乘积的高半字 |
| [asc::fixed_divisor](fixed_divisor.md) | SIMT | 保存无符号正除数和预计算的倒数参数，供同一线程反复求商和余数 |
| [asc::fixed_divisor::fixed_divisor](fixed_divisor_fixed_divisor.md) | SIMT | 构造时保存 divisor 并计算倒数参数；divisor 为 1 时走专门路径 |
| [asc::divide_by](divide_by.md) | SIMT | 返回无符号整数商 |
| [asc::remainder_by](remainder_by.md) | SIMT | 返回 value 除以已保存除数的余数，即从 value 减去商和除数的乘积 |
| [asc::fast_divide](fast_divide.md) | SIMT | 对两个 float 执行 x / y |
| [asc::integer_average](integer_average.md) | SIMT | 计算两个同型整数的平均值 |
| [asc::dot_accumulate](dot_accumulate.md) | SIMT | 在 initial 上累加打包点积 |
| [asc::vector_value](vector_value.md) | SIMD | 封装一组原生 SIMD 寄存器元素，供带掩码的数学函数接收和返回 |
| [asc::vector_mask](vector_mask.md) | SIMD | 保存参与运算的位置，可用 first_n_mask 或 next_mask 构造 |
| [asc::next_mask](next_mask.md) | SIMD | 从 remaining 取一批有效元素，按元素宽度调用 asc_update_mask 并更新剩余数量 |
| [asc::first_n_mask](first_n_mask.md) | SIMD | 选择本寄存器的前 count 个位置 |
| [asc::mask_bits](mask_bits.md) | SIMD | 将有效位置写成 1，其余位置写成 0，使用对应宽度的无符号寄存器 |
| [asc::mask_from_bits](mask_from_bits.md) | SIMD | 取各位置最低位构造掩码，最低位为 1 的位置参与计算 |
| [asc::with_mask](with_mask.md) | SIMD | 将 mask 实参传给 operation 并调用一次 |
| [asc::gather](gather.md) | SIMD | 按各有效位置的元素下标调用 asc_gather，从 UB 读取到寄存器 |
| [asc::scatter](scatter.md) | SIMD | 按各有效位置的元素下标调用 asc_scatter，将寄存器值写入 UB |
| [asc::load_vector](load_vector.md) | SIMD | 从 src[offset + i × stride] 加载有效位置 i 的元素 |
| [asc::store_vector](store_vector.md) | SIMD | 将有效位置 i 的值写入 dst[offset + i × stride] |
| [asc::load_interleaved_zero](load_interleaved_zero.md) | SIMD | 对于 16/32 位元素，偶数有效位置 i 读取 src[offset + i/2]，奇数位置不参与读取 |

## 主线接口

下表列出主线接口。[实验指南涵盖使用场景和昇腾底层实现](../../../../guide/experimental/cmath.md)。

| 接口 | 用途 |
| --- | --- |
| [asc::ceil_div](ceil_div.md) | 返回精确整数商向正无穷取整的值；正负操作数组合均适用。 |
| [asc::floor_div](floor_div.md) | 返回精确整数商向负无穷取整的值。它与负数的 C++ 向零截断不同。 |
| [asc::round_up](round_up.md) | 返回不小于非负整数 a 的最小正整数 b 的倍数。b 可以是任意正整数。 |
| [asc::integer_pow](integer_pow.md) | 精确计算整数底数的非负整数次幂，返回底数类型 T。 |
| [asc::integer_sqrt](integer_sqrt.md) | 精确返回非负整数平方根向下取整的 T 值 r，满足无界数学关系 r² <= value < (r+1)²。 |
| [asc::mul_hi](mul_hi.md) | 令 W 为 T 的无符号值位数，返回完整数学乘积 floor(left*right/2^W)，即乘积的高 W 位。 |
| [asc::sincos](sincos.md) | 输入角度单位为弧度，一次调用将正弦写入 sin_out、余弦写入 cos_out，返回 void。 |

整数幂的底数和指数分别推导类型，结果沿用底数类型。标量 `sincos` 通过两个指针写回结果。完整前置条件、特殊值、精度与输出对象要求见各接口页面。
