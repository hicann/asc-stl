# asc::std::complex::real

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

头文件路径为：`<asc/std/complex>`。

`asc::std::complex::real`返回复数实部。

标准语义参考：[cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex)。

## 函数原型

所属类型：[`asc::std::complex`](complex.md)。

### 原型1

```cpp
// asc::std::complex 类内的声明节选；模板形参和其他成员由所属类提供。
value_type real() const volatile noexcept;
```

### 原型2

```cpp
// asc::std::complex 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr value_type real() const noexcept;
```

### 原型3

```cpp
// asc::std::complex 类内的声明节选；模板形参和其他成员由所属类提供。
void real(value_type value) volatile noexcept;
```

### 原型4

```cpp
// asc::std::complex 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr void real(value_type value) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

无参数。

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待写入实部的新值（value_type标量，无量纲）。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待写入实部的新值（value_type标量，无量纲）。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `value_type` | 返回复数实部。 |
| 原型2 | `value_type` | 返回复数实部。 |
| 原型3 | `void` | 无返回值。 |
| 原型4 | `void` | 无返回值。 |

## 约束说明

- 仅提供页面声明的float或`complex<float>`运算。
- 接口可用性取决于相应的float数学能力。

## 调用示例

### SIMT 编程：扣除同相偏置

每个 SIMT 线程读一个由两个 float 组成的记录，将结果以相邻实部、虚部写回。 本例参考值为 1+i。

```cpp
#include <asc/std/complex>

__global__ void complex_real_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    x.real(x.real() - reference.real());
    const auto adjusted = x;
    output[2 * i] = adjusted.real();
    output[2 * i + 1] = adjusted.imag();
}
```

### SIMD 编程：扣除同相偏置并缩放通道

每个通道附带一组复校准系数。控制代码从通道的 I/Q 描述符和参考值 1+i 求出实值同相增益，对该通道连续 8 个实值输入执行一次向量缩放。

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_complex_real_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void complex_real_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    x.real(x.real() - reference.real());
    const auto adjusted = x;
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_complex_real_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [`asc::std::complex`](complex.md)
- [本头文件的接口列表](asc_std_complex.md)
