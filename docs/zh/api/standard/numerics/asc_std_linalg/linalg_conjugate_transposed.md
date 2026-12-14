# asc::std::linalg::conjugate_transposed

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

头文件路径为：`<asc/std/linalg>`。

`asc::std::linalg::conjugate_transposed`创建共轭转置的非拥有多维视图。

标准语义参考：[cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg)。

## 函数原型

```cpp
namespace asc::std::linalg {
template<class ElementType, class Extents, class Layout, class Accessor> constexpr auto conjugate_transposed(mdspan<ElementType, Extents, Layout, Accessor> input);
} // namespace asc::std::linalg
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ElementType` | 视图访问的元素类型，决定读取、变换和返回值的类型。 |
| `Extents` | 多维视图使用的维度、索引映射、布局或访问策略类型。 |
| `Layout` | 多维视图使用的维度、索引映射、布局或访问策略类型。 |
| `Accessor` | 多维视图使用的维度、索引映射、布局或访问策略类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `input` | 输入 | 提供非拥有多维数据视图；底层存储须在视图使用期间有效。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `auto` | 返回共轭转置的非拥有多维视图。 |

## 约束说明

- 转置仅适用于rank为2的矩阵视图或映射；两个维度和对应步长互换，不提供任意阶轴重排。

- 对所依赖mdspan/accessor/缩放与共轭运算已交付的有效实例为Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：按记录读取正交滤波系数

两个复数抽头构成 1×2 响应矩阵。取其共轭转置的 (1,0)，用该系数的虚部混合同相输入。 每个线程用一个描述符的结果缩放该条记录的值。

```cpp
#include <asc/std/linalg>

__global__ void mix_conjugate_transposed(const float* tables, const float* samples,
                              float* output, unsigned count)
{
    const auto chan = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (chan >= count) {
        return;
    }
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    using Complex = asc::std::complex<float>;
    Complex taps[] = {Complex(a, b), Complex(c, d)};
    using Shape = asc::std::extents<unsigned, 1, 2>;
    asc::std::mdspan<Complex, Shape> response(taps);
    const auto adjoint = asc::std::linalg::conjugate_transposed(response);
    const float coefficient = adjoint(1, 0).imag();
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD 编程：为连续块复用正交滤波系数

两个复数抽头构成 1×2 响应矩阵。取其共轭转置的 (1,0)，用该系数的虚部混合同相输入。 一核读取一个通道的描述符，用相同系数在向量寄存器中缩放连续 8 个样本。

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_conjugate_transposed_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_conjugate_transposed_tile(__gm__ float* input, __gm__ float* tables,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned chan = block_idx;
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    using Complex = asc::std::complex<float>;
    Complex taps[] = {Complex(a, b), Complex(c, d)};
    using Shape = asc::std::extents<unsigned, 1, 2>;
    asc::std::mdspan<Complex, Shape> response(taps);
    const auto adjoint = asc::std::linalg::conjugate_transposed(response);
    const float coefficient = adjoint(1, 0).imag();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_conjugate_transposed_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

### Host 编程：计算两传感器的复二阶矩

对两个时刻的信号计算 AᴴA / 2。零均值输入下，该结果也是协方差。底层存储在整个归约期间有效。

```cpp
#include <asc/std/linalg>

bool verify_example()
{
    using Complex = asc::std::complex<float>;
    Complex values[4] = {{1.0f, 1.0f}, {2.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, -1.0f}};
    using E = asc::std::extents<int, 2, 2>;
    asc::std::mdspan<Complex, E> samples(values);
    // The normalized adjoint borrows values, which must remain alive during the reduction.
    const auto adjoint = asc::std::linalg::scaled(
        0.5f, asc::std::linalg::conjugate_transposed(samples));
    Complex covariance[4]{};
    for (int j = 0; j < 2; ++j) {
        for (int k = 0; k < 2; ++k) {
            for (int r = 0; r < 2; ++r) {
                covariance[j * 2 + k] += adjoint(j, r) * samples(r, k);
            }
        }
    }
    return covariance[0] == Complex(1.0f, 0.0f) &&
        covariance[1] == Complex(1.0f, -1.0f) &&
        covariance[2] == Complex(1.0f, 1.0f) &&
        covariance[3] == Complex(3.0f, 0.0f) && values[0] == Complex(1.0f, 1.0f);
}
```

## 关联API

- [本头文件的接口列表](asc_std_linalg.md)
