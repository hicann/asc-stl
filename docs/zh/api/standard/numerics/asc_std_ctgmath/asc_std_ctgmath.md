# 头文件asc/std/ctgmath

## 产品支持情况

本页的 Kernel 示例适用于 Ascend 950PR。

## 功能说明

`<asc/std/ctgmath>` 同时包含 `<asc/std/cmath>` 和 `<asc/std/complex>`。实数和复数运算复用这两个头文件中的声明。C++17 和 C++20 均可使用该包含路径。

## 使用方式

```cpp
#include <asc/std/ctgmath>
```

## 约束说明

`abs(float)` 和 `abs(const complex<float>&)` 均返回 `float`。复数重载在设备上使用 SIMT 模式。`norm` 返回模的平方，`conj` 返回 `complex<float>` 类型的共轭值。

## 调用示例

### SIMT 编程：逐样本计算幅度误差

每个线程读取交错 I/Q 数组中的一个复数和对应的实数目标幅度。内层复数重载求模，外层实数重载求与目标幅度之差的绝对值。例如 3+4i 的目标幅度为 7，误差为 2。

```cpp
#include <asc/std/ctgmath>

__global__ void measure_iq_error(const float* iq, const float* amplitude,
                                 float* error, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> x(iq[2 * i], iq[2 * i + 1]);
    error[i] = asc::std::abs(asc::std::abs(x) - amplitude[i]);
}
```

### SIMD 编程：按通道噪声设置功率下限

每个向量核读取该通道噪声参考的实部和虚部，用模平方作为功率下限。一次搬入 8 个连续 float 功率值，在向量寄存器中逐元素取较大值后写回。噪声参考为 1+2i 时，小于 5 的功率值提升至 5。

```cpp
#include <asc/std/ctgmath>
#include "c_api/asc_simd.h"

__simd_vf__ inline void floor_tile(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void floor_spectrum_power(__gm__ float* input, __gm__ float* iq, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const float real = iq[2 * id];
    const float imag = iq[2 * id + 1];
    const asc::std::complex<float> noise(real, imag);
    const float floor = asc::std::norm(noise);
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    floor_tile(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

[实数数学接口](../asc_std_cmath/asc_std_cmath.md)、[norm 重载](../asc_std_complex/norm.md)、[conj 重载](../asc_std_complex/conj.md)、[复数接口列表](../asc_std_complex/asc_std_complex.md)
