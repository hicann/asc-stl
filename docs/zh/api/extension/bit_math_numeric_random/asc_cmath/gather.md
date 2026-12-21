# asc::gather

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

按各有效位置的元素下标调用 asc_gather，从 UB 读取到寄存器。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class T, class Index> vector_value<T> gather(asc::std::span<__ubuf__ const T> src, vector_value<Index> indices, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | 寄存器元素类型；位宽决定每个寄存器的位置数。 |
| `src` | UB 只读输入视图。 |
| `Index`, `indices` | 每个有效位置的元素下标。`Index` 必须是整数；`sizeof(T) <= 2` 时宽度为 16 位，否则为 32 位。 |
| `active` | 有效位置掩码，按与 `T` 相同的元素宽度构造。 |

## 返回值说明

返回 `vector_value<T>`。使用参与读取的位置。

## 约束说明

在 950 AIV 的 SIMD 向量函数内调用。调用方须保证每个有效下标均可由索引寄存器表示，并位于 UB 视图范围内。

## 调用示例

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void copy_lanes(__ubuf__ float* dst, __ubuf__ float* src, __ubuf__ unsigned* offsets)
{
    unsigned count = 8;
    asc::vector_mask mask = asc::first_n_mask<float>(count);
    asc::vector_value<float> value = asc::load_vector<float>({src, 64}, 0, 1, mask);
    auto indices = asc::load_vector<unsigned>({offsets, 64}, 0, 1, mask);
    value = asc::gather<float>({src, 64}, indices, mask);
    asc::store_vector<float>({dst, 64}, 0, 1, value, mask);
}
#endif
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
