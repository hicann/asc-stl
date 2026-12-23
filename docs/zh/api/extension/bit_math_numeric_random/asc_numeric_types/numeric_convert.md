# `asc::numeric_convert`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

按指定策略转换一个标量。头文件为 `<asc/numeric_types>`。

实验版的 `asc::pack_int4` 和 `asc::unpack_int4` 在 AIV 上一次处理 64 个 INT32 元素和 32 个打包字节。两个方向使用 B32 掩码，未选中的位置为零。`is_numeric_conversion_supported_v` 仅查询标量 `numeric_convert`。参见[SIMD 寄存器示例和底层接口](../../../../../../experimental/docs/zh/numeric_types.md)。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class To, rounding_mode R = rounding_mode::nearest_even,
         saturation_mode S = saturation_mode::none, class From>
To numeric_convert(From value) noexcept;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `To` | 目标值类型，调用时显式指定。 |
| `From` | 源值类型。调用转换函数时由 `value` 推导，查询支持性时显式给出。 |
| `R` | [舍入方向](rounding_mode.md)，默认 `nearest_even`。 |
| `S` | [饱和策略](saturation_mode.md)，默认 `none`。 |
| `value` | 源数值或已初始化的包装对象。已有原始编码时先调用 `from_bits`。 |

## 返回值说明

按值返回 `To`。下方按入口列出同一模板支持的调用。没有输出指针、状态码、UB 视图或寄存器重载。

### 实验版

实验版在 Host、昇腾 950 的 SIMT 与 SIMD 标量代码中提供八种低精度浮点标量与 `float` 的双向转换。将 `experimental/include` 置于 `include` 前面，使用 C++17 或 C++20、严格浮点模式，Kernel 目标为 `dav-3510`。

| 目标或方向 | 舍入 R / 饱和 S | 数值语义 |
| --- | --- | --- |
| `float16`、`bfloat16` | 四种方向 / `none` | 纯 SIMT 使用 SDK 的 FP16、BF16 转换，其余用整数位运算仿真。 |
| `float8_e4m3fn`、`float8_e5m2` | `nearest_even` / `none` 或 `finite` | 最大有限值分别为 448、57344。溢出时 `none` 分别得到 NaN、带符号无穷，`finite` 限幅并将 NaN 转为零。 |
| `float8_e8m0` | `nearest_even`、`toward_zero`、`toward_positive` / `none` 或 `finite` | 无符号二次幂。零映射为最小值 2^-127，负数和 NaN 映射到 255。就近按数值距离，中点取偶数编码。超出指数上界时 `none` 返回 255，`finite` 返回 254。 |
| `hifloat8` | `nearest_even` / `none` 或 `finite` | 用变长指数与尾数表示，零只有一个编码。NaN 为 0x80，无穷为 0x6f 或 0xef。`finite` 将溢出限制到 ±32768。 |
| `float4_e2m1`、`float4_e1m2` | `nearest_even` / `none` 或 `finite` | 标量占一字节，低四位有效。两种策略都限制到 ±6 或 ±1.75，NaN 转为零。 |
| 浮点包装 → `float` | `nearest_even` / `none` | 还原数值，不保证 NaN 载荷。 |
| `asc::std::int32_t` → `int4` | `nearest_even` / `finite` | 限制到 [−8, 7] 后编码。 |
| `int4` → `asc::std::int32_t` | `nearest_even` / `none` | 对四位补码做符号扩展。 |

`numeric_convert<To, R, S>(value)` 推导源类型。默认 `R` 为 `nearest_even`，默认 `S` 为 `none`。浮点包装之间可以直接转换，先精确展开有限输入到 `float`，再按目标格式舍入。同类型直接保留编码。`x2` 格式用 `pack_elements` 和 `unpack_element` 分别处理两个编码。定义 `__FAST_MATH__` 时所有组合均关闭。

纯 SIMT 的 FP16 和 BF16 分别调用 `__float2half_{rn,rz,ru,rd}`、`__float2bfloat16_{rn,rz,ru,rd}` 及 `__half2float`、`__bfloat162float`。四个后缀依次表示就近取偶、向零、向正无穷、向负无穷。FP8、HiFloat8 和 FP4 标量使用软件仿真。设备原生类型映射只交换位表示。

### 安装版

下表的 F 表示 `float16`、`bfloat16`、`float8_e4m3fn`、`float8_e5m2` 中的一种。四种舍入方向均可传入，只有浮点收窄需要舍入。

| From → To | S | 结果 |
| --- | --- | --- |
| `float` → F | `none` 或 `finite` | 按 `R` 舍入，再按 `S` 处理越界。 |
| F → `float` | `none` 或 `finite` | 有限值精确展开。`finite` 把源无穷转成同符号的最大有限 `float`。 |
| `asc::std::int32_t` → `int4` | 仅 `finite` | 限制到 [−8, 7]，保留四位二补码。 |
| `int4` → `asc::std::int32_t` | `none` 或 `finite` | 0 到 7 原样返回，8 到 15 减 16。 |

其他组合均不支持，包括同型拷贝、`double`、包装类型之间的直转、E8M0、HiFloat8 和打包类型。需要 FP16 转 BF16 时先展开成 `float`。

### 两版共用的调用示例

以下调用都在 `asc` 命名空间下。`x` 为 `float`，`h` 为 `float16`，`n` 为 `asc::std::int32_t`，`q` 为 `int4`。

| 调用 | 结果 |
| --- | --- |
| `numeric_convert<float16>(x)` | `x = 1.5f` 得到 FP16 编码 `0x3e00`。 |
| `numeric_convert<float>(h)` | `h` 的编码为 `0x3e00` 时返回 `1.5f`。 |
| `numeric_convert<int4, rounding_mode::nearest_even, saturation_mode::finite>(n)` | `n = -9` 时得到编码 `0x8`。省略第三个模板参数将无法编译。 |
| `numeric_convert<asc::std::int32_t>(q)` | `q` 的编码为 `0x8` 时返回 −8。 |

## 约束说明

使用无 cv/ref 值类型和有效的枚举值。浮点路径要求 IEEE binary32 和严格浮点编译。定义 `__FAST_MATH__` 时，安装版只关闭浮点转换，实验版连同整数转换一起关闭。不支持的组合不参与重载决议。安装版保留有符号零，下溢可产生次正规数或带符号零。NaN 规范化后丢弃原符号和载荷。需要原样搬运时使用位接口。

## 调用示例

将 `0x1.003p0f` 和 `-0x1.003p0f` 向零舍入到 FP16。结果为 `0x3c00` 和 `0xbc00`，分别表示 1 和 −1。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void store_half(const float* src, asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto value = asc::numeric_convert<asc::float16,
        asc::rounding_mode::toward_zero>(src[i]);
    dst[i] = asc::to_bits(value);
}
```

## 关联 API

[`is_numeric_conversion_supported_v`](is_numeric_conversion_supported_v.md) · [`rounding_mode`](rounding_mode.md) · [`saturation_mode`](saturation_mode.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
