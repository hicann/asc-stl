# `asc::is_numeric_conversion_supported_v`

## 产品支持情况

昇腾 950PR / 950DT，BiSheng 15，`dav-3510`，SIMT 和 SIMD 标量代码。Host 无需安装 CANN。支持 C++17 和 C++20。

## 功能说明

在编译期检查目标、源和策略的组合。头文件为 `<asc/numeric_types>`。

实验版的 `asc::pack_int4` 和 `asc::unpack_int4` 在 AIV 上一次处理 64 个 INT32 元素和 32 个打包字节。两个方向使用 B32 掩码，未选中的位置为零。`is_numeric_conversion_supported_v` 仅查询标量 `numeric_convert`。参见[SIMD 寄存器示例和底层接口](../../../../../../experimental/docs/zh/numeric_types.md)。

## 声明

以下声明位于 `namespace asc`，省略编译属性和模板约束。

```cpp
template<class To, class From, rounding_mode R = rounding_mode::nearest_even,
         saturation_mode S = saturation_mode::none>
inline constexpr bool is_numeric_conversion_supported_v = /* implementation-defined */;
```

## 参数说明

| 名称 | 含义 |
| --- | --- |
| `To` | 目标值类型，调用时显式指定。 |
| `From` | 源值类型。调用转换函数时由 `value` 推导，查询支持性时显式给出。 |
| `R` | [舍入方向](rounding_mode.md)，默认 `nearest_even`。 |
| `S` | [饱和策略](saturation_mode.md)，默认 `none`。 |

## 返回值说明

返回编译期布尔值。`<int4, asc::std::int32_t>` 默认为 `false`，指定 `nearest_even, finite` 后在严格模式下为 `true`。查询值不检查输入范围，也不表示存在原生类型。

## 约束说明

实验版支持 Host 和 Kernel 标量转换。按目标格式查询[舍入和饱和策略](numeric_convert.md)。

使用无 cv/ref 值类型和有效的枚举值。浮点路径要求 IEEE binary32 和严格浮点编译。定义 `__FAST_MATH__` 时，安装版只关闭浮点转换，实验版连同整数转换一起关闭。

## 调用示例

在核函数编译阶段检查 FP16 写回路径，避免把不支持的类型带入计算。输入 `1.5f` 写出 `0x3e00`。

使用一维 SIMT 网格，`count` 为逻辑元素数。输入和输出使用独立存储。

```cpp
#include <asc/numeric_types>

__global__ void convert_tile(const float* src, asc::std::uint16_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using out = asc::float16;
    static_assert(asc::is_numeric_conversion_supported_v<out, float>);
    dst[i] = asc::to_bits(asc::numeric_convert<out>(src[i]));
}
```

## 关联 API

[`numeric_convert`](numeric_convert.md) · [`numeric_format_traits`](numeric_format_traits.md) · [`<asc/numeric_types>`](asc_numeric_types.md)
