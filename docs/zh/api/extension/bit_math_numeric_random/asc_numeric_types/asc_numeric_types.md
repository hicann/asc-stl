# `<asc/numeric_types>`：低精度数值格式

## 产品支持情况

C++17 / C++20。Host 无需安装 CANN。设备侧面向昇腾 950PR / 950DT 的 BiSheng 15、`dav-3510`。原生类型互转仅在设备映射可用时提供。

## 功能说明

实验版在 Host、昇腾 950 的 SIMT 与 SIMD 标量代码中提供八种低精度浮点标量与 `float` 的双向转换。将 `experimental/include` 置于 `include` 前面，使用 C++17 或 C++20、严格浮点模式，Kernel 目标为 `dav-3510`。

写回低精度数据前先区分输入的含义。已有的 FP16 编码 `0x3e00` 用 `from_bits<float16>` 读取，数值 `1.5f` 用 `numeric_convert<float16>` 舍入，原生 `half` 用 `from_native_numeric<float16>` 接入。三条路径都能得到相同的包装值。

| API | 用途 |
| --- | --- |
| [`asc::numeric_format_traits`](numeric_format_traits.md) | 按包装类型查询格式、存储布局和原生类型 |
| [`asc::from_bits`](from_bits.md) | 从已有编码构造包装对象 |
| [`asc::to_bits`](to_bits.md) | 读取完整的无符号存储编码 |
| [`asc::pack_elements`](pack_elements.md) | 把两个四位编码合为一个字节 |
| [`asc::unpack_element`](unpack_element.md) | 从打包字节取出一个四位编码 |
| [`asc::is_numeric_conversion_supported_v`](is_numeric_conversion_supported_v.md) | 在编译期检查目标、源和策略的组合 |
| [`asc::numeric_convert`](numeric_convert.md) | 按指定策略转换一个标量 |
| [`asc::pack_int4(values, active)`](../../../../../../experimental/docs/zh/numeric_types.md) | 实验版 AIV 将 64 个 INT32 饱和到 [−8, 7]，相邻两项按低、高四位打包成 32 字节 |
| [`asc::unpack_int4(packed, active)`](../../../../../../experimental/docs/zh/numeric_types.md) | 实验版 AIV 将 32 字节中的 64 个四位有符号值扩展为 INT32 |
| [`asc::rounding_mode`](rounding_mode.md) | 选择浮点收窄的舍入方向 |
| [`asc::saturation_mode`](saturation_mode.md) | 决定溢出和无穷的处理方式 |
| [`asc::native_numeric_t`](native_numeric_t.md) | 取得与包装对象编码相同的原生类型 |
| [`asc::to_native_numeric`](to_native_numeric.md) | 将包装值按位交给同格式原生类型 |
| [`asc::from_native_numeric`](from_native_numeric.md) | 将原生值按位读为同格式包装对象 |

## 类型与表示

类型和枚举分别省略 `asc::` 和 `asc::numeric_format::` 前缀。三列数字依次表示每个元素的位数、整个对象的位数和元素数。原生类型列给出当前头文件使用的编译器类型名。

| 包装类型 | `format` | `bits/storage_bits/lanes` | 原生类型 | 编码 |
| --- | --- | --- | --- | --- |
| `float16` | `fp16` | 16/16/1 | `half` | binary16，1/5/10，偏置 15 |
| `bfloat16` | `bf16` | 16/16/1 | `bfloat16_t` | BF16，1/8/7，偏置 127 |
| `float8_e4m3fn` | `fp8_e4m3fn` | 8/8/1 | `float8_e4m3_t` | 最大有限值 448，有 NaN，无无穷 |
| `float8_e5m2` | `fp8_e5m2` | 8/8/1 | `float8_e5m2_t` | 最大有限值 57344，有无穷和 NaN |
| `float8_e8m0` | `fp8_e8m0` | 8/8/1 | `float8_e8m0_t` | 编码 0 到 254 表示 `2^(code-127)`，255 表示 NaN |
| `hifloat8` | `hif8` | 8/8/1 | `hifloat8_t` | D 域决定指数和尾数位数 |
| `float4_e2m1x2` | `fp4_e2m1x2` | 4/8/2 | `float4_e2m1x2_t` | 两个 E2M1，幅值 0、0.5、1、1.5、2、3、4、6 |
| `float4_e1m2x2` | `fp4_e1m2x2` | 4/8/2 | `float4_e1m2x2_t` | 两个 E1M2，幅值从 0 到 1.75，步长 0.25 |
| `int4x2` | `int4x2` | 4/8/2 | `int4x2_t` | 两个四位二补码，仅 SIMD 有原生映射 |
| `int4` | `int4` | 4/8/1 | — | 四位二补码，范围 [−8, 7]，高四位为零 |
| `float4_e2m1` | `fp4_e2m1` | 4/8/1 | — | 实验版，单元素 |
| `float4_e1m2` | `fp4_e1m2` | 4/8/1 | — | 实验版，单元素 |

FP16 和 BF16 的大小和对齐均为 2 字节，其余均为 1 字节。这些包装都保留平凡默认构造和标准布局。局部变量 `T x;` 须先写再读。`T{}` 得到全零编码，`float8_e8m0{}` 表示 `2^-127`，该格式无法表示数值零。赋值和复制保留编码。

## 与标准侧的区别

| 任务 | `asc::std` | `asc` |
| --- | --- | --- |
| 查看位表示 | `bit_cast` 复制等大小、可平凡复制对象的表示。 | `from_bits<int4>` 限制编码为 0 到 15，`pack_elements` 明确低、高四位的顺序。 |
| 限制数值范围 | `saturating_cast` 以普通目标整数类型的上下界为准。 | `int4` 占一个字节，数值范围仍为 [−8, 7]。实验版在 Host 和 Kernel 上还可指定 FP16、BF16 的舍入方向。 |
| 选择计算路径 | `is_integral`、`is_floating_point` 和 `is_arithmetic` 对这些包装类均为假。 | 分别查询格式、原生映射和具体转换组合。 |

## 昇腾底层接口与实现

[SIMT 内置变量](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_variables.html)在示例中用于分配工作。标量接口不负责启动线程或搬运整块数据。

| 操作 | 头文件实现 |
| --- | --- |
| [位读写与打包](../../../../../../include/asc/__numeric_types/bits.h) | 用无符号整数保存编码，按四位移位和掩码拆装。 |
| [安装版数值转换](../../../../../../include/asc/__numeric_types/conversion.h) | 提取符号、指数和有效位，用整数运算完成舍入、饱和或符号扩展。 |
| [实验版标量转换](../../../../../../experimental/include/asc/__numeric_types/conversion.h) | 纯 SIMT 的 FP16、BF16 复用 SDK。其他格式按编码规则仿真。 |
| [实验版寄存器转换](../../../../../../experimental/include/asc/__numeric_types/vector_int4.h) | [`asc_int322int16_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int322int16.html) 收窄后优先用 [`asc_int162int4x2_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int4x2.html)，缺少相应重载时组合 [`asc_int162half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162half.html) 和 [`asc_half2int4x2_rn_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2int4x2.html)。反向使用 [`asc_int4x22int16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int4x22int16.html) 和 [`asc_int162int32`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int32.html)。 |
| [原生互转](../../../../../../include/asc/__numeric_types/native.h) | 用 `asc::std::bit_cast` 复制同格式表示，兼容路径读写 `int4x2_t` 的公开字节。 |

## 约束说明

`from_bits<int4>`、`pack_elements` 的四位输入须在 0 到 15 之间。`unpack_element` 的索引只能为 0 或 1。两版都拒绝无效常量表达式。安装版运行期违规调用 `asc::std::terminate`。实验版默认关闭检查，违反先决条件时行为未定义。

SIMT 使用普通指针。SIMD 标量接口先把 GM 或 UB 的编码读入局部标量，再转换并写回。寄存器接口在严格浮点模式下使用 B32 掩码，未选中的元素为零。请勿在包装数组和原生数组之间强制转换指针。`asc_stl_lib_has_numeric_types` 表示头文件能力，具体转换仍需按目标和编译配置查询。

## 调用示例

在 Host 上为权重算子准备输入。三个整数经饱和后为 `[-8, 7, -1]`，打包为两个字节 `[0x78, 0x0f]`。设备端的[打包](pack_elements.md)与[解包](unpack_element.md)示例采用相同布局。

```cpp
#include <asc/numeric_types>

int main()
{
    using r = asc::rounding_mode;
    using s = asc::saturation_mode;
    const asc::std::int32_t src[] = {-9, 7, -1};
    constexpr unsigned count = sizeof(src) / sizeof(src[0]);
    asc::std::uint8_t dst[count / 2 + count % 2]{};
    for (unsigned i = 0; i < count; i += 2) {
        const auto lo = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(src[i]);
        const asc::std::int32_t next = i + 1 < count ? src[i + 1] : 0;
        const auto hi = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(next);
        dst[i / 2] = asc::to_bits(asc::pack_elements<asc::int4x2>(asc::to_bits(lo), asc::to_bits(hi)));
    }
    return dst[0] == 0x78 && dst[1] == 0x0f ? 0 : 1;
}
```

## 关联 API

[实验入口与算子示例](../../../../../../experimental/docs/zh/numeric_types.md) · [`<asc/type_traits>`](../../type_traits_and_utilities/asc_type_traits/asc_type_traits.md) · [`<asc/numeric>`](../asc_numeric/asc_numeric.md)

[Issue #85](https://gitcode.com/cann/asc-stl/issues/85) · [SIMD](https://asc.gitcode.com/api/SIMD-API/basic_api/data_structures/builtin_data_types.html) · [SIMT](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_data_types.html) · [OCP MX v1.0](https://www.opencompute.org/documents/ocp-microscaling-formats-mx-v1-0-spec-final-pdf)
