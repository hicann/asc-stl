# asc::std::complex::complex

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

`asc::std::complex::complex`按本页所列构造形态初始化`complex`对象。

标准语义参考：[cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex)。

## 函数原型

所属类型：[`asc::std::complex<T>`](complex.md)。当前`T`仅支持`float`。以下为该类型可直接使用的构造声明。

### 默认及标量构造

```cpp
constexpr complex(const T& real = T(), const T& imag = T()) noexcept;
```

### 复制构造

```cpp
constexpr complex(const complex& other) noexcept = default;
```

### 移动构造

```cpp
constexpr complex(complex&& other) noexcept = default;
```

### Host系统复数转换

```cpp
template<class U>
complex(const ::std::complex<U>& other) noexcept;
```

最后一种形式仅可在Host调用，将系统复数的两个成分分别转换为`float`。ASC复数间的转换模板不会放宽目标和源ASC类型的限制；`asc::std::complex<double>`不能实例化，本页不将它列作可用输入。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 所属ASC复数的成分类型，当前须为`float`。 |
| `U` | Host系统复数输入的成分类型，须能通过`static_cast<float>`转换。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `real` | 输入 | 初始实部，省略时为0。 |
| `imag` | 输入 | 初始虚部，省略时为0。 |
| `other` | 输入 | 提供实部与虚部的源复数；系统复数转换可能发生精度损失。 |

## 返回值说明

无返回值。

## 约束说明

- `asc::std::complex`当前只支持`float`成分类型；源为系统`::std::complex<U>`时不受ASC源类型限制，但只能在Host转换。
- 复制和移动构造复制两个浮点成分，不借用源对象存储。
- 默认及ASC同类型构造可在相应Host／Device编程模式使用；系统复数转换需要Host标准库。
- `volatile`限定的成分访问和设置成员见各成员页；它们不改变这里的构造重载集合。

## 调用示例

### SIMT 编程：将 I/Q 分量配对

每个 SIMT 线程读一个由两个 float 组成的记录，将结果以相邻实部、虚部写回。

```cpp
#include <asc/std/complex>

__global__ void complex_complex_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    const Complex adjusted(in_phase, quadrature);
    output[2 * i] = adjusted.real();
    output[2 * i + 1] = adjusted.imag();
}
```

### SIMD 编程：将 I/Q 分量配对并缩放通道

每个通道附带一组复校准系数。控制代码从通道的 I/Q 描述符求出实值同相增益，对该通道连续 8 个实值输入执行一次向量缩放。

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_complex_complex_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void complex_complex_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    const Complex adjusted(in_phase, quadrature);
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_complex_complex_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_complex.md)
