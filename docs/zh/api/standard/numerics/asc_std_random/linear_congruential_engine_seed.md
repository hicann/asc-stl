# asc::std::linear_congruential_engine::seed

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

`asc::std::linear_congruential_engine::seed`使用指定种子重置随机数引擎状态。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 函数原型

所属类型：[`asc::std::linear_congruential_engine`](linear_congruential_engine.md)。

### 原型1

```cpp
// asc::std::linear_congruential_engine 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr void seed(result_type seed) noexcept;
```

### 原型2

```cpp
// asc::std::linear_congruential_engine 类内的声明节选；模板形参和其他成员由所属类提供。
template<class Sseq, enable_if_t<detail::__is_seed_sequence<Sseq, linear_congruential_engine>::value, int> = 0>
constexpr void seed(Sseq& sequence) noexcept;
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `seed` | 输入 | 用于初始化或重置伪随机数引擎状态的种子值。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Sseq` | 种子序列类型；须可无参调用sequence()产生无符号整数，不是标准seed_seq的generate(first, last)协议。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `sequence` | 输入/输出 | 用于初始化或重置伪随机数引擎状态的种子值。 |

## 返回值说明

无返回值。

## 约束说明

- 两种重载都先将种子整数对引擎的实际模数取余。`M` 为零时保留 `result_type` 的低位。若 `C` 为零且余数为零，初始状态取 1，否则取该余数。
- 种子对象通过无参调用 `sequence()` 提供一个整数。

- 提供不接收seed_seq的标准seed、discard、生成和相等比较成员。

## 调用示例

### SIMT 编程：生成可重放的样本掩码

token 是该记录的种子。读取一个随机字的最低位作为 0 或 1，与数据相乘。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_linear_congruential_engine_seed(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    Engine engine;
    engine.seed(token);
    const float gain = static_cast<float>(engine() & 1u);
    output[i] = value * gain;
}
```

### SIMD 编程：生成可重放的样本掩码并应用于整块

token 是该记录的种子。读取一个随机字的最低位作为 0 或 1，与数据相乘。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_linear_congruential_engine_seed_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_linear_congruential_engine_seed_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    Engine engine;
    engine.seed(token);
    const float gain = static_cast<float>(engine() & 1u);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_linear_congruential_engine_seed_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [`asc::std::linear_congruential_engine`](linear_congruential_engine.md)
- [本头文件的接口列表](asc_std_random.md)
