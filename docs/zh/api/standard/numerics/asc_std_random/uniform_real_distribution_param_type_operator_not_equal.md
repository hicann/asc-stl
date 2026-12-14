# `asc::std::operator!=`（uniform_real_distribution::param_type）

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

比较分布的参数对象，上下界均相等时两者相等。

## 函数原型

以下为`asc::std`命名空间中的友元函数声明；执行空间宏已省略。

```cpp
// 位于 uniform_real_distribution<RealType>::param_type 类体内。
friend constexpr bool operator!=(const param_type& left, const param_type& right) noexcept;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

## 返回值说明

返回`bool`，比较关系成立时为`true`，否则为`false`。

## 约束说明

- 当前`RealType`只支持`float`。这是非模板友元，通过ADL查找。

## 调用示例

### SIMT 编程：生成通道增益

按记录种子在 [0.5,1.5) 内抽取连续幅值因子。 若当前通道请求的区间与基准配置不同，就保留原幅值。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_uniform_real_distribution_param_type_operator_not_equal(const unsigned* tokens, const float* input,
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
    const auto baseline = distribution.param();
    Distribution requested(0.5f, token % 2 ? 1.5f : 2.0f);
    const bool changed = baseline != requested.param();
    const float gain = !changed ? static_cast<float>(distribution(engine)) : 1.0f;
    output[i] = value * gain;
}
```

### SIMD 编程：生成通道增益并应用于整块

按记录种子在 [0.5,1.5) 内抽取连续幅值因子。 若当前通道请求的区间与基准配置不同，就保留原幅值。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_uniform_real_distribution_param_type_operator_not_equal_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_uniform_real_distribution_param_type_operator_not_equal_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_real_distribution<float>;
    Engine engine(token);
    Distribution distribution(0.5f, 1.5f);
    const auto baseline = distribution.param();
    Distribution requested(0.5f, token % 2 ? 1.5f : 2.0f);
    const bool changed = baseline != requested.param();
    const float gain = !changed ? static_cast<float>(distribution(engine)) : 1.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_uniform_real_distribution_param_type_operator_not_equal_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_random.md)
