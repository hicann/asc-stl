# asc::std::numbers::inv_sqrtpi_v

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

头文件路径为：`<asc/std/numbers>`。

`asc::std::numbers::inv_sqrtpi_v` 表示圆周率平方根的倒数 1/√π。以 `float` 实例化后的值约为 0.564189613。

标准语义参考：[cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers)。

## 声明

```cpp
namespace asc::std::numbers {
template<class Tp> inline constexpr Tp inv_sqrtpi_v = __numbers<Tp>::__inv_sqrtpi();
}
```

## 约束说明

- C++17 和 C++20 均支持。`Tp` 是类型模板参数，当前实现仅提供 `float`；实例化 `int`、`double` 或 `long double` 会触发编译期断言。
- 同名模板有两种限定写法，`asc::std::inv_sqrtpi_v<float>` 和 `asc::std::numbers::inv_sqrtpi_v<float>` 使用相同的单精度值。读取独立的双精度命名对象请使用 `asc::std::numbers::inv_sqrtpi`。

## 调用示例

### SIMT 编程：归一化高斯核并按索引取样

输入保存已按 exp(−x²) 计算的采样。每个线程按一个有效索引选取输入并转换为单位积分高斯密度的采样，输出顺序与索引顺序一致。例如 0.5 对应约 0.282095。

```cpp
#include <asc/std/numbers>

__global__ void normalize_gaussian_named_fp32(const float* input, const unsigned* indices,
                    float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float factor = asc::std::numbers::inv_sqrtpi_v<float>;
    output[i] = input[indices[i]] * factor;
}
```

### SIMD 编程：归一化高斯核的连续块处理

每个向量核处理连续 8 个 float，输入为已按 exp(−x²) 计算的采样，输出为单位积分高斯密度的采样。把统一换算系数传给向量标量乘法，一次写回 32 字节。例如输入 0.5 对应约 0.282095。

```cpp
#include <asc/std/numbers>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_numbers_inv_sqrtpi_v_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void normalize_density_named_fp32(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    constexpr float gain = asc::std::numbers::inv_sqrtpi_v<float>;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_numbers_inv_sqrtpi_v_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_numbers.md)
