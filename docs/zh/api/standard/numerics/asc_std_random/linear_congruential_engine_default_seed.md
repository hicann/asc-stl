# asc::std::linear_congruential_engine::default_seed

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

`asc::std::linear_congruential_engine::default_seed`给出当前随机引擎的默认种子、递推参数或轮次数值。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 声明

以下位于`linear_congruential_engine<UIntType, A, C, M>`类内。

```cpp
static constexpr result_type default_seed = 1u;
```

## 约束说明

- 提供不接收seed_seq的标准seed、discard、生成和相等比较成员。

## 调用示例

### SIMT 编程：按引擎配置重放掩码

重放描述符的字段 token 与引擎的 default_seed 一致时，使用固定种子的掩码；不匹配时保留输入供后续处理。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_linear_congruential_engine_default_seed(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    Engine engine(7);
    const bool compatible = token == Engine::default_seed;
    const float gain = compatible ? static_cast<float>(engine() & 1u) : 1.0f;
    output[i] = value * gain;
}
```

### SIMD 编程：按引擎配置重放掩码并应用于整块

重放描述符的字段 token 与引擎的 default_seed 一致时，使用固定种子的掩码；不匹配时保留输入供后续处理。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_linear_congruential_engine_default_seed_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_linear_congruential_engine_default_seed_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    Engine engine(7);
    const bool compatible = token == Engine::default_seed;
    const float gain = compatible ? static_cast<float>(engine() & 1u) : 1.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_linear_congruential_engine_default_seed_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [`asc::std::linear_congruential_engine`](linear_congruential_engine.md)
- [本头文件的接口列表](asc_std_random.md)
