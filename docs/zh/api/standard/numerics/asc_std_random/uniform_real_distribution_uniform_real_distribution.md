# asc::std::uniform_real_distribution::uniform_real_distribution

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

构造float均匀实数分布，并设置或保留默认的半开采样区间。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 函数原型

### 原型1

```cpp
constexpr asc::std::uniform_real_distribution<float>::uniform_real_distribution() noexcept;
```

### 原型2

```cpp
constexpr explicit asc::std::uniform_real_distribution<float>::uniform_real_distribution(const param_type& parameters) noexcept;
```

### 原型3

```cpp
constexpr explicit asc::std::uniform_real_distribution<float>::uniform_real_distribution(float a, float b = 1.0F) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `parameters` | 输入 | 分布参数对象引用；以其保存的半开采样区间初始化本分布。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `a` | 输入 | 半开采样区间的下界；当 a < b 时，生成值满足 a <= x < b。 |
| `b` | 输入 | 半开采样区间的上界；省略时为1.0F（见原型3的默认实参）。 |

## 返回值说明

无返回值。

## 约束说明

仅支持 `float`。构造参数时要求 `a <= b` 且 `b - a` 不超过 `numeric_limits<float>::max()`。开启断言时检查这两项。`a < b` 时结果位于 `[a, b)`，本实现对相等的端点返回 `a`。

## 调用示例

### SIMT 编程：生成通道增益

按记录种子在 [0.5,1.5) 内抽取连续幅值因子。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_uniform_real_distribution_uniform_real_distribution(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_real_distribution<float>;
    Engine engine(token);
    Distribution distribution(0.5f, 1.5f);
    const float gain = static_cast<float>(distribution(engine));
    output[i] = value * gain;
}
```

### SIMD 编程：生成通道增益并应用于整块

按记录种子在 [0.5,1.5) 内抽取连续幅值因子。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_uniform_real_distribution_uniform_real_distribution_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_uniform_real_distribution_uniform_real_distribution_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_real_distribution<float>;
    Engine engine(token);
    Distribution distribution(0.5f, 1.5f);
    const float gain = static_cast<float>(distribution(engine));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_uniform_real_distribution_uniform_real_distribution_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_random.md)
