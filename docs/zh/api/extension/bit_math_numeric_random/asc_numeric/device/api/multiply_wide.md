# `asc::multiply_wide`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

按 part 选择 32 位输入的低半或高半，生成相同符号性的完整 64 位乘积。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class To, class T>
__simd_callee__ vector_value<To> multiply_wide(
    vector_value<T> x, vector_value<T> y, unsigned part, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `x` | 按相同位置配对的操作数。 |
| `y` | 按相同位置配对的操作数。 |
| `part` | 0 选择低半，1 选择高半。其他值返回全零寄存器。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

返回承载结果的向量寄存器。

## 约束说明

读写 UB 前须完成输入搬运，所有有效位置都应落在视图范围内。

## 调用示例

对 32 位计数与权重求完整乘积。示例返回低半组的 64 位结果寄存器，最多 32 个有效元素。

在 VF 内处理 1 至 64 个连续元素，尾部由 active 掩码控制。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_callee__ inline asc::vector_value<asc::std::uint64_t> weighted_counts(
    __ubuf__ const unsigned* counts, __ubuf__ const unsigned* weights, unsigned n)
{
    const auto active = asc::first_n_mask<unsigned>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(counts, n), 0, 1, active);
    const auto w = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(weights, n), 0, 1, active);
    return asc::multiply_wide<asc::std::uint64_t>(x, w, 0, active);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/multiply_wide.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
