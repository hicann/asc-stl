# asc::log10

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

逐元素计算以十为底的对数。UB 结果写入 `dst`。UB 重载由 `asc_vf_call` 启动 SIMT 线程，计算使用 `log10f`。SIMD 寄存器重载使用 `asc_ln + asc_mul_scalar` 计算 active 选中的位置，并返回寄存器结果。

对正实数取常用对数，100 的数学结果为 2。UB 和寄存器重载采用不同计算路径。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class T>
void log10(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept;

template<class T>
vector_value<T> log10(vector_value<T> input, vector_mask active) noexcept;
```

## 参数说明

**UB 重载**

| 参数 | 说明 |
| --- | --- |
| `T` | UB 输入元素类型，支持 `float` 和原生 `half`。 |
| `dst` | 可写 UB 视图，每个位置接收对应输入位置的运算结果，类型为 `T`。 |
| `x` | 只读 UB 输入视图，长度以元素计。 |
| `work` | 保留的 UB 字节工作区。本实现可传 `{}`。 |

**SIMD 寄存器重载**

| 参数 | 说明 |
| --- | --- |
| `T` | 寄存器元素类型。原生类型包括 `float`、`half`。 |
| `input` | 输入寄存器，每个有效位置提供一个操作数。 |
| `active` | 有效位置掩码，按与 `T` 相同的元素宽度构造。 |

## 返回值说明

UB 重载返回 `void`，结果写入输出视图。调用方须在 950 AIV 上传入等长的输入和输出，非空视图的起始地址均须按 32 字节对齐。视图均为空时跳过计算。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。

寄存器重载直接返回 `vector_value<T>`。用 `active` 选中的位置读取或写回结果。

## 约束说明

UB 重载在 950 AIV 上使用 SIMT 线程逐元素计算，`half` 输入先转为 `float`。输入和输出均须指向可访问的 UB 存储区。寄存器重载在 SIMD 向量函数内调用。

## 调用示例

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__aicore__ inline void apply_log10(__ubuf__ float* dst,
    __ubuf__ const float* x,
    unsigned count)
{
    asc::log10<float>({dst, count}, {x, count}, {});
}

__simd_callee__ inline asc::vector_value<float> apply_lanes(asc::vector_value<float> x, asc::vector_mask active)
{
    return asc::log10(x, active);
}
#endif
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
