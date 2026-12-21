# asc::mask_bits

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

将有效位置写成 1，其余位置写成 0，使用对应宽度的无符号寄存器。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class T, class Bits> void mask_bits(vector_mask in, Bits& out) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | 16 或 32 位元素类型。 |
| `Bits` | 与 `T` 同宽的无符号位寄存器或兼容寄存器包装类型。 |
| `in` | 输入掩码。 |
| `out` | 输出寄存器引用，有效位置写 1，其余位置写 0。 |

## 返回值说明

`void`，结果写入 `out`。

## 约束说明

用于 950 AIV 的 SIMD 向量函数。仅支持 16 位或 32 位位置，位寄存器宽度须匹配。

## 调用示例

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void copy_lanes(__ubuf__ float* dst, __ubuf__ float* src)
{
    unsigned count = 8;
    asc::vector_mask mask = asc::first_n_mask<float>(count);
    vector_uint32_t bits;
    asc::mask_bits<float>(mask, bits);
    mask = asc::mask_from_bits<float>(bits);
    asc::vector_value<float> value = asc::load_vector<float>({src, 64}, 0, 1, mask);
    asc::store_vector<float>({dst, 64}, 0, 1, value, mask);
}
#endif
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
