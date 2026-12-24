# `asc::vector_cast`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

按指定舍入和饱和模式转换 UB 元素或寄存器 lane。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
__aicore__ execution_status vector_cast(asc::std::span<asc_stl_lib_simt_ubuf To> dst, asc::std::span<asc_stl_lib_simt_ubuf const From> src) noexcept;

template <class To, rounding_mode R = rounding_mode::nearest_even, saturation_mode S = saturation_mode::none, class From>
__simd_callee__ vector_value<To> vector_cast(vector_value<From> src, unsigned part, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `src` | 提供输入元素的寄存器或视图。 |
| `part` | 同宽时忽略。异宽时取 0 至位宽比减 1，越界返回全零寄存器。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

UB 重载返回 `execution_status`。`success()` 为真时可使用结果，失败时通过 `code()` 判断原因。不支持的类型或转换模式组合返回 `unsupported`，不写入 `dst`。支持的转换要求两个视图等长。定义 `asc_stl_lib_enable_device_assertions` 后，长度不等会终止执行。默认关闭这项诊断，调用前仍须保证等长。

寄存器重载直接返回结果向量。

## 约束说明

`rounded_cast<To>(value)` 默认舍入到最近偶数，例如 2.5 和 3.5 转为整数分别得到 2 和 4。`R` 仅在浮点转整数时选择舍入方式。定向舍入调用 CANN 的单精度 SIMT 数学函数，使用 `float` 输入以保留源精度。调用方须保证输入有限且舍入或截断后的值能由目标整数表示；NaN、无穷和越界输入没有饱和或错误返回。寄存器与 UB 的 `vector_cast` 均默认 `nearest_even`、`none`（不饱和）。

## 调用示例

### 用饱和转换输出字节图像

量化算子已把像素舍入为 int32_t。UB 重载按两个视图的长度处理整块，用 finite 将每个整数限制在 uint8_t 范围。对 [-4,0,127,300] 得到 [0,0,127,255]。寄存器重载额外接收 part 和 active，以便调用方安排窄化结果在寄存器中的位置。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status store_pixels(__ubuf__ unsigned char* pixels,
                                                     __ubuf__ const int* quantized, unsigned count)
{
    return asc::vector_cast<unsigned char, asc::rounding_mode::nearest_even, asc::saturation_mode::finite>(
        asc::std::span(pixels, count), asc::std::span(quantized, count));
}
#endif
```

[完整场景](../../../../../../guide/experimental/numeric.md)

### 在 VF 中把像素舍入为整数

一次处理 UB 中的 1 至 64 个 float。输入须为有限值且舍入结果在 int 范围内。输入和输出同为 32 位，part 取 0，active 只选中有效样本。默认的最近偶数舍入将 [1.5,2.5,3.5] 转为 [2,2,4]。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void round_pixels(__ubuf__ const float* src, __ubuf__ int* dst, unsigned n)
{
    auto active = asc::first_n_mask<float>(n);
    auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(src, n), 0, 1, active);
    auto rounded = asc::vector_cast<int>(x, 0, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf int>(dst, n), 0, 1, rounded, active);
}
#endif
```

[完整场景](../../../../../../guide/experimental/numeric.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/cast.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
