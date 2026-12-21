# asc::std::generate_canonical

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

头文件路径为：`<asc/std/random>`。

`asc::std::generate_canonical`使用调用方随机引擎生成指定精度的浮点随机值。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 函数原型

```cpp
namespace asc::std {
template<class RealType, size_t Bits, class URng> constexpr RealType generate_canonical(URng& generator) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RealType` | 随机引擎或分布产生的数值类型；须符合当前引擎或分布的整数／浮点要求。 |
| `Bits` | 请求的随机精度位数；实际精度不超过float的有效位数，可能需要多次调用generator。 |
| `URng` | 均匀随机位生成器类型，提供无参调用、min和max。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `generator` | 输入/输出 | 提供随机数的生成器；调用时其状态可能推进。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `RealType` | 返回[0, 1)区间的归一化float值，可能消耗多个引擎输出。 |

## 约束说明

- 随机数引擎由调用方提供，并且必须满足URBG要求。
- 结果类型为float。
生成器必须满足 `min() < max()`。此条件在编译期检查。

## 调用示例

### SIMT 编程：生成乘性扰动

使用记录种子，生成 [0,1) 内的单精度权重并缩放输入。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_generate_canonical(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    Engine engine(token);
    const float gain = asc::std::generate_canonical<float, 12>(engine);
    output[i] = value * gain;
}
```

### SIMD 编程：生成乘性扰动并应用于整块

使用记录种子，生成 [0,1) 内的单精度权重并缩放输入。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_generate_canonical_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_generate_canonical_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    Engine engine(token);
    const float gain = asc::std::generate_canonical<float, 12>(engine);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_generate_canonical_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_random.md)
