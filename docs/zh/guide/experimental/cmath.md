# `<asc/cmath>` 实验接口

查阅[逐接口文档](../../api/extension/bit_math_numeric_random/asc_cmath/asc_cmath.md)可查看原型、约束和示例。

启用 C++17 或 C++20，将仓库的 `experimental/include` 放在 `include` 之前，再包含此头文件。

## 提供什么能力

- **用整数计算块数、边界和位宽。** 主线已有定向整除、向上对齐、整数幂、整数平方根、无符号乘积高位及标量 `sincos`。实验入口补充向下对齐、无符号绝对值、十进制整数对数和有符号乘积高位。
- **在昇腾 950 AIV 上做批量数学运算。** 数据在 UB 时，传入等长的输入、输出视图。数据已经在 SIMD 寄存器里时，传入寄存器和有效位置掩码，可直接求平方根、对数、舍入或融合乘加。
- **在 SIMT 线程内复用固定除数或处理打包整数。** 可预计算同一除数的倒数参数，反复求商和余数，也可计算定向舍入的平均值或短整数点积。

## 与标准侧有什么区别

| 计算任务 | 标准侧 `<asc/std/cmath>` | 扩展侧 `<asc/cmath>` |
| --- | --- | --- |
| 计算需要的块数 | `ceil` 对已经求出的浮点值取整。 | `ceil_div(130, 64)` 直接用整数得到 3，避免先转浮点。负数也能指定商的取整方向。 |
| 求平方根 | `asc::std::sqrt(x)` 求单个数的浮点平方根。 | `integer_sqrt(15)` 得 3。寄存器重载用掩码选取有效位置。UB 重载按视图长度将浮点结果写回。 |
| 融合乘加 | `asc::std::fma(x, y, z)` 对标量计算一次融合乘加。 | 寄存器重载对有效位置计算，UB 重载对三段输入的对应元素计算。 |

## 整数运算与标量函数

- `ceil_div` 和 `floor_div` 接受同类型整数。除数须非零，商须能用返回类型表示。`unsigned_abs` 返回无符号值，可以表示最小有符号整数的绝对值。
- 在 SIMT 线程中反复使用同一个无符号正除数时，可先构造 `fixed_divisor<UInt>`，再用 `divide_by` 求商、用 `remainder_by` 求余数。
- 标量 `asc::sincos(x, &s, &c)` 接受弧度，分别将正弦和余弦写入 `s` 和 `c`。`float` 重载支持 Host 和纯 SIMT，`double` 重载用于 Host，`long double` 支持取决于 Host 配置。

## 主要函数原型与参数

以下原型位于 `namespace asc`，省略编译属性和整数模板的启用条件。`round_down(value, multiple)` 的两个参数同型，`value` 非负，`multiple` 为正，返回不大于 `value` 的最大整倍数。UB 重载的输入、输出长度必须相同，非空缓冲区起始地址须按 32 字节对齐。输入支持 `float` 和原生 `half`，后者转为 `float` 计算后写回。`work` 保留为工作区参数，本实现可传空视图。UB `sincos` 的两个输出与输入应分别使用独立缓冲区。

```cpp
template<class T> constexpr T round_down(T value, T multiple) noexcept;
template<class T> vector_value<T> sqrt(vector_value<T> input, vector_mask active) noexcept;
template<class T> void sqrt(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x, asc::std::span<__ubuf__ asc::std::byte> work) noexcept;
```

寄存器重载 `sqrt(input, active)` 返回有效位置的 `vector_value<T>`。例如计算 130 个元素时，调用 `sqrt(dst, x, {})`，两个视图的长度均为 130。UB 重载返回 `void`，结果写入输出视图。调用方须在 950 AIV 上传入等长的输入和输出，非空视图的起始地址均须按 32 字节对齐。视图均为空时跳过计算。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。

## 每项功能对应的昇腾底层接口

| 功能 | 实现 |
| --- | --- |
| 整数对齐、幂、根、对数、绝对值、乘积高位 | 库内整数运算。向下对齐从非负输入扣除余数。十进制对数用整数除以 10 计数。64 位乘积高位由半字乘积与进位合成，有符号重载校正符号。 |
| 固定除数、平均值、打包点积、快速除法 | `integer_average` 分别累加半商和余数，按舍入方向修正。`dot_accumulate<8,...>` 累加四对字节，16 位形式将两个半字与另一操作数的高或低两个字节相乘。库内用移位、掩码和整数乘加实现。`fast_divide` 使用浮点除法。 |
| SIMD 寄存器数学 | `abs/sqrt/exp/log` 分别调用 `asc_abs/asc_sqrt/asc_exp/asc_ln`。`log2/log10` 再用 `asc_mul_scalar` 换底。`ceil/floor/rint/round/trunc` 分别调用同名的 `asc_` 接口。`fma` 以第三个输入作累加器，调用 `asc_fma`。 |
| UB 一元数学 | AIV 通过 `asc_vf_call` 启动 SIMT 线程，按下标读写 UB。绝对值、平方根、指数、对数分别使用 `fabsf/sqrtf/expf/logf/log2f/log10f`。舍入使用 `ceilf/floorf/rintf/roundf/truncf`，小数部分用原值减去向零截断值。 |
| UB 三角、双曲及特殊函数 | `sin/cos/tan/asin/acos/atan` 和相应双曲函数调用带 `f` 后缀的 SIMT 函数。`sincos` 分别计算正弦与余弦。`erf/erfc/lgamma/cyl_bessel_i0` 对应 `erff/erfcf/lgammaf/cyl_bessel_i0f`。 |
| UB 多输入和分类 | `pow/fmod/hypot/fma` 对应 `powf/fmodf/hypotf/fmaf`。`isfinite/isinf/isnan` 将各位置的判断结果写为一个字节的 0 或 1。 |

## 主要使用场景与价值

处理 130 个 `float` 时，一轮按 64 个位置计算，前两轮填满寄存器，最后一轮只需 2 个位置。可用 `first_n_mask<float>(2)` 生成掩码，传给 `load_vector`、`sqrt` 和 `store_vector`，最后一轮只读写这两个元素。如果输入已在 UB 且要计算整段，可直接传入长度为 130 的输入、输出视图。

[昇腾 SIMT 数学函数](https://gitcode.com/cann/asc-devkit/blob/634529fdbc4e2c04912bf7c24781fff297b79dcb/include/simt_api/math_functions.h) · [昇腾 VF 调用](https://gitcode.com/cann/asc-devkit/blob/634529fdbc4e2c04912bf7c24781fff297b79dcb/include/simt_api/common_functions.h)

### 使用示例

```cpp
#include <asc/cmath>

static_assert(asc::ceil_div(130, 64) == 3);
static_assert(asc::floor_div(-7, 3) == -3);

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && !defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
__aicore__ inline void roots(__ubuf__ float* out, __ubuf__ const float* in, unsigned n)
{
    asc::sqrt<float>({out, n}, {in, n}, {});
}
#endif
```
