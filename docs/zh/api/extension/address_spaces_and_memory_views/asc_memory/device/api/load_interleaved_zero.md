# `asc::load_interleaved_zero`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

对 16/32 位元素，偶数 lane 从 UB 顺序读数，奇数 lane 填零。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__simd_callee__ vector_value<T> load_interleaved_zero(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `src` | 提供输入元素的寄存器或视图。 |
| `offset` | 从视图首元素起算的元素偏移。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

返回承载结果的向量寄存器。

## 约束说明

读写 UB 前须完成输入搬运，所有有效位置都应落在视图范围内。

## 调用示例

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ const float* samples, __ubuf__ float* output, unsigned n)
{
    const auto active = asc::first_n_mask<float>(2 * n);
    const auto x = asc::load_interleaved_zero(asc::std::span<__ubuf__ const float>(samples, n), 0, active);
    asc::store_vector(asc::std::span<__ubuf__ float>(output, 2 * n), 0, 1, x, active);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/vector_access.h)
- [寄存器索引与带步幅的读写](../registers.md)
- [Tensor API · load_gather](https://asc.gitcode.com/api/SIMD-API/tensor_api/reg_vector_compute/register_load/load_gather.html)
