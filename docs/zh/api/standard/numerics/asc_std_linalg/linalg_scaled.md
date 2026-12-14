# asc::std::linalg::scaled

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

`asc::std::linalg::scaled`创建按标量缩放元素的非拥有多维视图。

标准语义参考：[cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg)。

## 函数原型

以下返回类型通过访问器的公共成员类型表达；`add_const_t`与头文件中的返回类型等价。

```cpp
namespace asc::std::linalg {
template<class ScalingFactor, class Element, class Extents, class Layout, class Accessor>
constexpr mdspan<add_const_t<typename scaled_accessor<ScalingFactor, Accessor>::element_type>,
    Extents, Layout, scaled_accessor<ScalingFactor, Accessor>>
scaled(ScalingFactor scaling_factor, mdspan<Element, Extents, Layout, Accessor> input);
} // namespace asc::std::linalg
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ScalingFactor` | 缩放因子的类型；须可与元素值相乘。 |
| `Element` | 底层多维视图的元素类型。 |
| `Extents` | 底层多维视图的维度类型。 |
| `Layout` | 底层多维视图的布局类型。 |
| `Accessor` | 底层多维视图的访问器类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `scaling_factor` | 输入 | 标量缩放因子；视图中每个元素按该因子缩放后读取。 |
| `input` | 输入 | 提供非拥有多维数据视图；底层存储须在视图使用期间有效。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `mdspan<add_const_t<typename scaled_accessor<ScalingFactor, Accessor>::element_type>, Extents, Layout, scaled_accessor<ScalingFactor, Accessor>>` | 返回按标量缩放元素的非拥有多维视图。 |

## 约束说明

- 缩放因子须能与底层元素类型相乘；结果类型由乘法表达式确定。
- 返回视图借用`input`的存储，复制映射和缩放访问器；底层存储须在返回视图使用期间保持有效。
- 读取通过缩放访问器计算结果，不修改底层元素；Device使用还要求底层访问器、存储地址空间和乘法运算支持对应编程模式。

## 调用示例

### SIMT 编程：按记录读取校准通道增益

通过缩放视图从 2×2 权重矩阵读取 (1,0)。取出的系数为原权重的两倍，原矩阵仍供其他通道读取。 每个线程用一个描述符的结果缩放该条记录的值。

```cpp
#include <asc/std/linalg>

__global__ void mix_scaled(const float* tables, const float* samples,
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
    float matrix[] = {a, b, c, d};
    using Shape = asc::std::extents<unsigned, 2, 2>;
    asc::std::mdspan<float, Shape> weights(matrix);
    const auto calibrated = asc::std::linalg::scaled(2.0f, weights);
    const float coefficient = calibrated(1, 0);
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD 编程：为连续块复用校准通道增益

通过缩放视图从 2×2 权重矩阵读取 (1,0)。取出的系数为原权重的两倍，原矩阵仍供其他通道读取。 一核读取一个通道的描述符，用相同系数在向量寄存器中缩放连续 8 个样本。

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_scaled_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_scaled_tile(__gm__ float* input, __gm__ float* tables,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned chan = block_idx;
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    float matrix[] = {a, b, c, d};
    using Shape = asc::std::extents<unsigned, 2, 2>;
    asc::std::mdspan<float, Shape> weights(matrix);
    const auto calibrated = asc::std::linalg::scaled(2.0f, weights);
    const float coefficient = calibrated(1, 0);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_scaled_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_linalg.md)
