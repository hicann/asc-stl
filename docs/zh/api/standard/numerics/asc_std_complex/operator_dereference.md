# `asc::std::operator*`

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

`asc::std::operator*`执行复数乘法：原型1将两个`complex<float>`按复数乘法规则相乘；原型2将`complex<float>`的实部与虚部同乘`float`标量；原型3为`float`标量乘以`complex<float>`，与原型2的标量乘法结果相同。

标准语义参考：[cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex)。

## 函数原型

以下函数模板可用于Host、AI Core SIMD编程和AI Core SIMT编程；T当前只能为float。

```cpp
namespace asc::std {
template<class T> constexpr complex<T> operator*(const complex<T>& left, const complex<T>& right) noexcept;
}
```

```cpp
namespace asc::std {
template<class T> constexpr complex<T> operator*(const complex<T>& left, const T& right) noexcept;
}
```

```cpp
namespace asc::std {
template<class T> constexpr complex<T> operator*(const T& left, const complex<T>& right) noexcept;
}
```

Host另外提供两个按值接收float的非模板重载：

```cpp
namespace asc::std {
constexpr complex<float> operator*(const complex<float>& left, float right) noexcept;
}
```

```cpp
namespace asc::std {
constexpr complex<float> operator*(float left, const complex<float>& right) noexcept;
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | ASC复数成分类型，当前仅float。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 乘法左操作数，复数或标量float。 |
| `right` | 输入 | 乘法右操作数，复数或标量float。 |

两个复数按复数乘法计算；标量重载对实部、虚部同乘标量，不修改输入。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `asc::std::complex<float>` | 返回按对应复数算术规则计算出的复数值。 |
| 原型2 | `asc::std::complex<float>` | 返回按对应复数算术规则计算出的复数值。 |
| 原型3 | `asc::std::complex<float>` | 返回按对应复数算术规则计算出的复数值。 |

## 约束说明

- 仅提供页面声明的float或`complex<float>`运算。
- 接口可用性取决于相应的float数学能力。

## 调用示例

### SIMT 编程：校正频谱响应

每个 SIMT 线程读一个由两个 float 组成的记录，将结果以相邻实部、虚部写回。 本例参考值为 1+i。

```cpp
#include <asc/std/complex>

__global__ void operator_dereference_per_sample(const float* iq, float* output, unsigned count)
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
    const auto adjusted = x * reference;
    output[2 * i] = adjusted.real();
    output[2 * i + 1] = adjusted.imag();
}
```

### SIMD 编程：校正频谱响应并缩放通道

每个通道附带一组复校准系数。控制代码从通道的 I/Q 描述符和参考值 1+i 求出实值同相增益，对该通道连续 8 个实值输入执行一次向量缩放。

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_operator_dereference_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void operator_dereference_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    const auto adjusted = x * reference;
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_operator_dereference_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_complex.md)
