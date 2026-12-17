# `asc::gather`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

从 src 中按元素下标读取，对应位置接收所选元素。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T, class Index>
__aicore__ status gather(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src, asc::std::span<__ubuf__ const Index> indices) noexcept;

template <class T, class Index>
__simd_callee__ vector_value<T> gather(
    asc::std::span<__ubuf__ const T> src, vector_value<Index> indices, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `src` | 提供输入元素的寄存器或视图。 |
| `indices` | 元素下标，按元素计数。排序时用于输出原始位置。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

检查返回状态的 success() 后再使用目标数据。

返回承载结果的向量寄存器。

## 约束说明

`gather` 在 AIV 控制段执行 `dst[i] = src[indices[i]]`，`scatter` 执行 `dst[indices[i]] = src[i]`。传入动态长度 UB 视图及整数索引。目标或源的可用元素数不足时返回 `insufficient_storage`；下标越界或 `scatter` 写入重复位置时返回 `invalid_argument`。这些错误发生时目标保持原值。成功返回的 `status` 满足 `success()`。用 `wait_memory<asc::memory_space::global>()` 或 `wait_memory<asc::memory_space::unified_buffer>()` 等待相应空间的访存完成。

探测通过后，`gather` 和 `scatter` 对 32 字节对齐的 UB 起点以及官方支持的元素类型使用 `asc::te::experimental::load_gather`（元素索引模式）和 `store_scatter`。支持的元素类型为 8/16/32 位有符号或无符号整数、`half`、`bfloat16_t` 和 `float`。写回时，`active` 成为源 `reg_tensor` 的写掩码。有效的写入下标须互不重复。

## 调用示例

在 UB 内重排通道时，输入、输出和索引占用互不重叠的区域。输入为 RGB 三个通道，索引表为 `{2, 1, 0}` 时，输出按 BGR 排列。

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status reorder_channels(__ubuf__ float* dst, __ubuf__ const float* src,
    __ubuf__ const unsigned* order, unsigned channels)
{
    return asc::gather(asc::std::span(dst, channels), asc::std::span(src, channels),
        asc::std::span(order, channels));
}
#endif
```

[完整场景](../indexed.md)

### VF 寄存器重载

把 UB 中已经就绪的通道索引装入寄存器，处理 1 至 64 个通道。map 是 [0,n) 的排列，输入、输出和索引放在独立且 32 字节对齐的 UB 区域。

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void reorder_tile(__ubuf__ const float* samples, __ubuf__ const unsigned* map,
    __ubuf__ float* output, unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    asc::std::span<__ubuf__ const float> src(samples, n);
    asc::std::span<__ubuf__ float> dst(output, n);
    const auto index = asc::load_vector(asc::std::span<__ubuf__ const unsigned>(map, n), 0, 1, active);
    const auto reordered = asc::gather(src, index, active);
    asc::store_vector(dst, 0, 1, reordered, active);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/indexed_access.h)
- [Tensor 视图与 UB 索引访存](../indexed.md)
- [寄存器索引与带步幅的读写](../registers.md)
- [Tensor API · load_gather](https://asc.gitcode.com/api/SIMD-API/tensor_api/reg_vector_compute/register_load/load_gather.html)
