# asc::vector_value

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

封装一组原生 SIMD 寄存器元素，供带掩码的数学函数接收和返回。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template<class T> class vector_value;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | 寄存器元素类型；位宽决定每个寄存器的位置数。 |

## 类型说明

此类型保存一个向量寄存器的值。用 `load_vector` 从 UB 取得输入寄存器。

## 约束说明

用于 950 AIV 的 SIMD 向量函数。

## 调用示例

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__simd_vf__ inline void copy_lanes(__ubuf__ float* dst, __ubuf__ float* src)
{
    unsigned count = 8;
    asc::vector_mask mask = asc::first_n_mask<float>(count);
    asc::vector_value<float> value = asc::load_vector<float>({src, 64}, 0, 1, mask);
    asc::store_vector<float>({dst, 64}, 0, 1, value, mask);
}
#endif
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
