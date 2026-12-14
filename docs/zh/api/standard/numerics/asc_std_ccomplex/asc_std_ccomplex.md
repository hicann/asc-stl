# 头文件asc/std/ccomplex

## 产品支持情况

本页的 Kernel 示例适用于 Ascend 950PR。

## 功能说明

在 C++17 和 C++20 中，包含本头文件即可使用 `<asc/std/complex>`。复数类型、成员和运算符均在该头文件中声明。

## 使用方式

```cpp
#include <asc/std/ccomplex>
```

## 约束说明

当前实现支持 `asc::std::complex<float>`。两个分量均为 `float`，省略的分量初始化为零。具体运算支持的设备执行方式见相应接口页。

## 调用示例

### SIMD 编程：按通道响应校正功率谱

每个向量核处理一个通道的 8 个 float 功率值。通道响应以两个 float 给出，核在控制代码中求模平方，再将整个连续块乘以同一功率增益。例如响应 1+2i 将各功率值乘以 5。每个通道的输入和输出均占 32 字节。

```cpp
#include <asc/std/ccomplex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_channel_power_gain(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float real = iq[2 * tile];
    const float imag = iq[2 * tile + 1];
    const asc::std::complex<float> response(real, imag);
    const float gain = asc::std::norm(response);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

### SIMT 编程：互相关前逐频点相乘

一维网格覆盖 `count` 个频点。输入和参考频谱均按实部、虚部交错排列。每个线程将一个频点乘以对应参考频点的共轭，写回两个分量。例如输入 3+4i、参考 1+2i，得到 11−2i。

```cpp
#include <asc/std/ccomplex>

__global__ void correlate_iq(const float* samples, const float* reference,
                             float* correlation, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> x(samples[2 * i], samples[2 * i + 1]);
    const asc::std::complex<float> h(reference[2 * i], reference[2 * i + 1]);
    const auto product = x * asc::std::conj(h);
    correlation[2 * i] = product.real();
    correlation[2 * i + 1] = product.imag();
}
```

## 关联API

[复数构造](../asc_std_complex/complex_complex.md)、[共轭](../asc_std_complex/conj.md)、[乘法重载](../asc_std_complex/operator_dereference.md)、[完整接口列表](../asc_std_complex/asc_std_complex.md)
