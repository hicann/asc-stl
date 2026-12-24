# `asc::mask_offsets`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

在每个选中位置计算其前方有效 lane 的数量。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__simd_callee__ vector_value<T> mask_offsets(vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

返回承载结果的向量寄存器。

## 约束说明

**稀疏掩码。** 若只有位置 1 和 4 有效，`mask_offsets<uint32_t>(active)` 在这两处得到 0、1，分别表示前面有效元素的个数。它接受 `uint16_t` 和 `uint32_t`。`iota_values(10, 3, active)` 按原位置 `i` 计算 `10+3*i`，同样两处得到 13、22。

## 调用示例

为选中样本分配紧凑序号。若只启用 lane 1 和 4，这两个位置的结果依次是 0 和 1。

在 VF 内处理 1 至 64 个连续元素，尾部由 active 掩码控制。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ unsigned* output,
    unsigned n)
{
    const auto active = asc::first_n_mask<unsigned>(n);
    const auto result = asc::mask_offsets<unsigned>(active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf unsigned>(output, n), 0, 1, result, active);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/mask_offsets.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
