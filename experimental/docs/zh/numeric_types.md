# 低精度标量、SIMD 向量转换与打包

将 `experimental/include` 放在 `include` 前面即可选择实验版。只使用 `include` 时选择安装版。同一编译单元只选一个入口。两版都支持 C++17 和 C++20。

[十二种格式与逐接口示例](../../../docs/zh/api/extension/bit_math_numeric_random/asc_numeric_types/asc_numeric_types.md) · [转换支持表](../../../docs/zh/api/extension/bit_math_numeric_random/asc_numeric_types/numeric_convert.md) · [原生类型映射](../../../docs/zh/api/extension/bit_math_numeric_random/asc_numeric_types/native_numeric_t.md)

## 如何选择接口

- 浮点向量使用 `numeric_convert<To>(value, active, pos)`。FP16 与 BF16 等宽互转省略 `pos`。
- 输入来自文件或 GM，已是编码。`from_bits<T>(bits)` 按指定格式读取，`to_bits(value)` 原样写回。两者都保留 NaN 的符号和载荷。
- 输入是待量化的数。先用 `is_numeric_conversion_supported_v<To, From, R, S>` 检查，再用 `numeric_convert<To, R, S>(value)` 转换。函数从实参推导 `From`。这几个方向共用一个标量模板。批量处理 INT4 时，在 SIMD 寄存器中使用 `pack_int4` 和 `unpack_int4`。
- 输入是原生 `half`。用 `from_native_numeric<float16>(value)` 取得包装值。向原生算子传参时用 `to_native_numeric(value)`。只有 `numeric_format_traits<T>::has_native_type` 为真时才能使用这两个方向。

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

## 在 Host 和 Kernel 间传递编码

Host 用 `auto code = asc::to_bits(asc::numeric_convert<asc::float8_e4m3fn>(1.5f));` 得到 `0x3c`。把编码数组复制到 GM 后，每个 SIMT 线程展开一个权重。

```cpp
#include <asc/numeric_types>

__global__ void decode_weights(const unsigned char* src, float* dst, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < n) {
        auto w = asc::from_bits<asc::float8_e4m3fn>(src[i]);
        dst[i] = asc::numeric_convert<float>(w);
    }
}
```

## 把三个权重打包为两个字节

Host 按 `count / 2 + count % 2` 分配输出字节。输入和输出分开存放。`count` 为零时跳过启动。非空时按输出字节数配置一维网格，每个线程独占一个字节，避免两个线程分别更新同一字节的高、低四位。

```cpp
#include <asc/numeric_types>

__global__ void pack_weights(const asc::std::int32_t* src, asc::std::uint8_t* dst, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count / 2 + count % 2) {
        return;
    }
    using r = asc::rounding_mode;
    using s = asc::saturation_mode;
    const auto j = 2 * i;
    const auto low = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(src[j]);
    const asc::std::int32_t next = j + 1 < count ? src[j + 1] : 0;
    const auto high = asc::numeric_convert<asc::int4, r::nearest_even, s::finite>(next);
    dst[i] = asc::to_bits(asc::pack_elements<asc::int4x2>(asc::to_bits(low), asc::to_bits(high)));
}
```

| 线程 | 读取 | 限制到 [−8, 7] | 低四位和高四位 | 写出 |
| --- | --- | --- | --- | --- |
| 0 | −9、7 | −8、7 | `0x8`、`0x7` | `0x78` |
| 1 | −1，末项缺失 | −1、补零 | `0xf`、`0x0` | `0x0f` |

[解包核函数](../../../docs/zh/api/extension/bit_math_numeric_random/asc_numeric_types/unpack_element.md)使用原始元素数 3。线程 `i` 读 `src[i / 2]`，取 `i % 2` 指定的四位。`unpack_element` 返回无符号编码，随后用 `from_bits<int4>` 和 `numeric_convert<asc::std::int32_t>` 得到有符号权重。最终输出 `[-8, 7, -1]`。填充规则由算子决定，`pack_elements` 本身要求给齐两个编码。

## SIMD 寄存器上的浮点转换

在昇腾 950 的 AIV 向量函数中使用 `asc::numeric_convert<目标寄存器类型>`。采用 C++17 或 C++20、严格浮点模式和 `--asc-aicore-lang --npu-arch=dav-3510`。Host 标量转换写在普通 C++ 源文件中，单独编译。`is_numeric_conversion_supported_v` 仅查询标量组合。

### 函数原型与参数

以下用 `From` 归纳各个源寄存器重载，省略模板约束。`To` 显式指定，`From` 从 `value` 推导。返回一个 `To` 寄存器，函数内部不访问 GM 或 UB。

```cpp
template<class To, class From>
__simd_callee__ To numeric_convert(From value, vector_bool active) noexcept;

template<class To, class From, class Position>
__simd_callee__ To numeric_convert(From value, vector_bool active, Position pos) noexcept;
```

- `active` 按源寄存器中的位置选择数据，未参与转换的结果位置补零。等宽的 FP16 与 BF16 互转使用两个参数。
- 位宽不同时，用第三个参数 `pos` 指定窄寄存器中的位置。收窄时选择写入位置，展开时选择读取位置。必须传入表中对应的编译期标签。
- 奇偶标签为 `ASC_POSITION_EVEN` 和 `ASC_POSITION_ODD`，选择下标 `2*i` 和 `2*i+1`。四组标签为 `ASC_DISPERSE_FIRST_QUARTER`、`ASC_DISPERSE_SECOND_QUARTER`、`ASC_DISPERSE_THIRD_QUARTER`、`ASC_DISPERSE_FOURTH_QUARTER`，分别选择下标 `4*i` 到 `4*i+3` 中的一组。

### 官方接口与支持范围

每个方向直接调用一个官方接口。下表也给出显式目标类型，正向取 B，反向取 A。仅提供表中的重载。E8M0 仍使用标量转换。

| 输入 A | 输入 B | 位置标签 | A → B | B → A |
| --- | --- | --- | --- | --- |
| `vector_float` | `vector_half` | 奇偶 | [`asc_float2half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2half.html) | [`asc_half2float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2float.html) |
| `vector_float` | `vector_bfloat16_t` | 奇偶 | [`asc_float2bfloat16_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2bfloat16.html) | [`asc_bfloat162float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162float.html) |
| `vector_half` | `vector_bfloat16_t` | 无 | [`asc_half2bfloat16_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2bfloat16.html) | [`asc_bfloat162half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162half.html) |
| `vector_float` | `vector_fp8_e4m3fn_t` | 四组 | [`asc_float2e4m3_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2e4m3.html) | [`asc_e4m32float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e4m32float.html) |
| `vector_float` | `vector_fp8_e5m2_t` | 四组 | [`asc_float2e5m2_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2e5m2.html) | [`asc_e5m22float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e5m22float.html) |
| `vector_float` | `vector_hifloat8_t` | 四组 | [`asc_float2hif8_rna`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_float2hif8.html) | [`asc_hif82float`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_hif82float.html) |
| `vector_half` | `vector_hifloat8_t` | 奇偶 | [`asc_half2hif8_rna`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2hif8.html) | [`asc_hif82half`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_hif82half.html) |
| `vector_bfloat16_t` | `vector_fp4x2_e2m1_t` | 四组 | [`asc_bfloat162e2m1x2_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162e2m1x2.html) | [`asc_e2m1x22bfloat16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e2m1x22bfloat16.html) |
| `vector_bfloat16_t` | `vector_fp4x2_e1m2_t` | 四组 | [`asc_bfloat162e1m2x2_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_bfloat162e1m2x2.html) | [`asc_e1m2x22bfloat16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_e1m2x22bfloat16.html) |

`_rn` 为就近取偶。HiFloat8 收窄使用 `_rna`，中点向远离零的方向舍入。例如 `1.0625f` 在向量转换后还原为 `1.125f`，标量 `nearest_even` 还原为 `1.0f`。向量重载不接受标量舍入和饱和参数，不修改[饱和配置](https://asc.gitcode.com/api/SIMD-API/c_api/spr/asc_set_saturation_flag.html)，溢出及特殊值遵循对应指令和当前配置。

### 掩码与存储位置

- FP32、16 位、8 位输入分别使用 B32、B16、B8 前缀掩码。将前 `n` 个 FP32 转成 FP8，使用 `asc_update_mask_b32(n)`。按同组位置展开前 `n` 个结果时，使用覆盖前 `4*n` 个字节的 B8 掩码。构造掩码会更新传入的计数变量。
- BF16 与 FP4 按对处理。相邻两个 BF16 的四位编码依次放在同一字节的低四位和高四位。处理 `m` 对时，收窄用 B16 覆盖 `2*m` 项，展开用 B8 覆盖 `4*m` 字节。奇数尾项先补零，写回时只保留有效项。
- 位置标签会留下空位。需要连续的 FP8 或 FP4 数据时，调用者应另做重排。`numeric_convert` 保留硬件布局。

### 算子示例

每个 Block 读一行 64 个 FP32，先量化成 E4M3FN，再恢复为 FP32，便于检查量化误差。`count` 为每行有效元素数，范围 0 到 64。输入、输出均预留完整一行，输出尾部补零。

```cpp
#include <asc/numeric_types>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void quantize_row(__ubuf__ float* x, __ubuf__ float* y, unsigned count)
{
    unsigned bytes = 4 * count;
    const auto write_mask = asc_update_mask_b32(count);
    const auto read_mask = asc_update_mask_b8(bytes);
    auto codes = asc::numeric_convert<vector_fp8_e4m3fn_t>(
        asc_loadalign(x), write_mask, ASC_DISPERSE_SECOND_QUARTER);
    auto values = asc::numeric_convert<vector_float>(codes, read_mask, ASC_DISPERSE_SECOND_QUARTER);
    asc_storealign(y, values, asc_create_mask_b32(PAT_ALL));
}
#endif

__global__ __vector__ void quantize_rows(__gm__ float* input, __gm__ float* output, unsigned count)
{
#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
    asc_init();
    __ubuf__ float x[64], y[64];
    asc_copy_gm2ub(x, input + block_idx * 64, sizeof(x));
    asc_sync();
    quantize_row(x, y, count);
    asc_sync();
    asc_copy_ub2gm(output + block_idx * 64, y, sizeof(y));
    asc_sync();
#endif
}
```

当 `count = 3` 时，FP8 编码位于字节下标 1、5、9。解码掩码覆盖前 12 个字节，位置标签选取其中的 1、5、9。[设备测试](../../test/numeric_types/vector_float.asc)独立执行两个方向，[Host 校验](../../test/numeric_types/vector_float.cpp)按字节检查各位置和掩码边界。

## SIMD 寄存器上的 INT4 转换

昇腾 950PR / 950DT 的 AIV 可以一次处理 64 个有符号权重。使用实验头、`dav-3510`、严格浮点模式和提供位置参数及寄存器排列接口的 CANN SDK。在 `__simd_vf__` 内调用，Host 和纯 SIMT 代码使用标量接口。`is_numeric_conversion_supported_v` 仅查询 `numeric_convert` 的标量组合。

```cpp
namespace asc {
__simd_callee__ inline vector_int4x2_t pack_int4(vector_int32_t values, vector_bool active) noexcept;
__simd_callee__ inline vector_int32_t unpack_int4(vector_int4x2_t packed, vector_bool active) noexcept;
}
```

| 函数 | 输入和返回值 |
| --- | --- |
| `pack_int4(values, active)` | `values` 含 64 个 INT32。每个选中的数限制到 [−8, 7]，用四位二补码表示。返回寄存器的字节 `j` 存放元素 `2*j`（低四位）和 `2*j+1`（高四位）。前 32 字节连续存放结果，其余 224 字节清零。 |
| `unpack_int4(packed, active)` | 只解释 `packed` 的前 32 字节。将每个四位编码按符号扩展为 INT32，按原顺序返回 64 个元素。`0xf` 解码为 −1。 |

`active` 是按 **INT32 元素** 选择的 B32 掩码，两个方向都使用同一粒度。未选中的位置写零，后面的元素不会向前移动。例如只选第 1 个位置（从 0 计数）且其值为 7，首字节就是 `0x70`。两个函数按值返回寄存器，不接收舍入或饱和参数，也不执行 GM 搬运。

### 官方接口如何组合

1. [`asc_int322int16_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int322int16.html) 按 `active` 饱和收窄，[`asc_pack_to_low`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_pack_to_low.html) 收集偶数位置。优先使用 [`asc_int162int4x2_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int4x2.html)。缺少带位置参数的重载时，依次使用 [`asc_int162half_rn`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162half.html) 和 [`asc_half2int4x2_rn_sat`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_half2int4x2.html)。INT16 的所有值都在 `half` 有限范围内，[−8, 7] 内的整数精确可表示，区间外的取整不改变最终饱和结果。
2. `ASC_DISPERSE_FIRST_QUARTER` 将字节放在 0、4、8 等位置。两次 [`asc_pack_to_low`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_pack_to_low.html) 将它们排成连续字节，[`asc_select`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_select.html) 保留前 32 字节并清零其余部分。
3. 解包时两次 [`asc_unpack_lower`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_unpack.html) 恢复间隔，[`asc_int4x22int16`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int4x22int16.html) 按符号展开。[`asc_intlv`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_permute_sel/asc_intlv.html) 将数据与零交错，[`asc_int162int32`](https://asc.gitcode.com/api/SIMD-API/c_api/reg_compute/reg_convert/asc_int162int32.html) 读取偶数位置并应用 `active`。

### 算子示例

每次处理 `count` 个元素，范围 0 到 64。两个 UB 缓冲区互不重叠，起始地址按 32 字节对齐。`asc_loadalign` 读取完整的 256 字节，短块也要预留可读空间并填充尾部。计算掩码不能缩短加载。外层核函数负责 GM 与 UB 之间的搬运及同步。

```cpp
#include <asc/numeric_types>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void pack_tile(__ubuf__ int32_t* src, __ubuf__ int4b_t* dst, unsigned count)
{
    unsigned remaining = count;
    auto active = asc_update_mask_b32(remaining);
    auto packed = asc::pack_int4(asc_loadalign(src), active);
    unsigned bytes = (count + 1) / 2;
    asc_storealign(dst, packed, asc_update_mask_b8(bytes));
}

__simd_vf__ inline void unpack_tile(__ubuf__ int4b_t* src, __ubuf__ int32_t* dst, unsigned count)
{
    auto active = asc_update_mask_b32(count);
    auto values = asc::unpack_int4(asc_loadalign(src), active);
    asc_storealign(dst, values, active);
}
#endif
```

`asc_update_mask_b32` 会更新传入的计数，所以打包时先复制 `count`。写回使用 B8 掩码，只写 `(count + 1) / 2` 字节。输入 `[-9, 7, -1]` 且 `count = 3` 时，输出 `0x78, 0x0f`。解包仍传 3，写回 `[-8, 7, -1]`。寄存器中未选中的元素为零，掩码存储不会覆盖目标缓冲区的其他位置。

[完整设备测试](../../test/numeric_types/vector_int4.asc)包含数据搬运和同步。[Host 校验](../../test/numeric_types/vector_int4.cpp)分别检查打包、解包和往返结果。

## 昇腾底层接口与库内实现

| 路径 | 执行方式 |
| --- | --- |
| 线程分工 | 示例使用[纯 SIMT 内置变量](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_variables.html) `blockIdx.x`、`blockDim.x`、`threadIdx.x`。索引乘法先提升到 64 位，再检查尾部边界。 |
| 位访问与打包 | 库内读写无符号存储。打包将高四位左移 4 位后与低四位按位或，解包右移后与 `0x0f` 按位与。 |
| 标量转换 | 纯 SIMT 的 FP16、BF16 复用 SDK，其余浮点格式按编码规则仿真。 |
| 原生互转 | 对应[SIMT 类型](https://asc.gitcode.com/api/SIMT-API/SIMT_programming_intro/extended_syntax/builtin_data_types.html)和[SIMD 类型](https://asc.gitcode.com/api/SIMD-API/basic_api/data_structures/builtin_data_types.html)。八种浮点及双元素浮点包装按位复制。SIMD 下，`int4x2_t` 可平凡复制时直接按位复制，旧版非平凡包装类型通过公开的 `val` 字段交换一个字节。两条路径都保留原始高、低半字节。 |

`int4` 和单元素 FP4 的 `from_bits` 输入、`pack_elements` 的两个输入均限 0 到 15。`unpack_element` 的索引限 0、1。无效常量表达式会被拒绝。运行时须满足先决条件，可定义 `asc_stl_lib_enable_assertions` 启用检查。

对照 CCCL 的格式、存储与转换分层，按昇腾格式定义包装和转换策略。HiFloat8 和 E1M2 使用昇腾编码。 [CCCL cast.h](https://github.com/NVIDIA/cccl/blob/9bffa830fcdf1bec1c7b6fef1d013d6c0ee69f79/libcudacxx/include/cuda/std/__floating_point/cast.h) · [Ascend](https://asc.gitcode.com/guide/technical_appendix/floating_point_computation/ascendc_data_type_summary.html)
