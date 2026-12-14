# asc::std::uniform_real_distribution::`operator()`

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

`asc::std::uniform_real_distribution::operator()`按`uniform_real_distribution`的可用运算符规则处理当前对象及操作数。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 函数原型

### 原型1

```cpp
template<class URng> constexpr float asc::std::uniform_real_distribution<float>::operator()(URng& engine) const noexcept;
```

### 原型2

```cpp
template<class URng> constexpr float asc::std::uniform_real_distribution<float>::operator()(URng& engine, const param_type& parameters) const noexcept;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `URng` | 无符号均匀随机位生成器，提供result_type、min()、max()和无参调用。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `engine` | 输入/输出 | 产生随机位；调用会推进其状态。 |
| `parameters` | 输入 | 原型2使用的分布区间参数，覆盖本次取样所用参数；不改变分布对象保存的参数。 |

原型1使用对象当前保存的参数。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `float` | 返回推进随机引擎后产生的下一个随机值。 |
| 原型2 | `float` | 返回推进随机引擎后产生的下一个随机值。 |

## 约束说明

- 仅提供`uniform_real_distribution<float>`。
- 结果位于指定的半开区间内，不提供double、long double及其他统计分布。
- 浮点舍入可能使仿射变换的中间结果等于上界，此时返回上界的前一个可表示值（且不低于下界）。此端点修正使用本库`bit_cast`：没有`__builtin_bit_cast`的Host编译器仍可经运行期回退使用；需要该修正的调用不能在该配置下常量求值。
- `philox4x32`配合默认`[0,1)`分布时，每个样本消费一个32位引擎输出。按张量元素索引划分随机流时应保持种子和全局输出偏移，不能在每个分块从同一种子重新开始；其他引擎或分布的消费数量应另行确认。

## 调用示例

### SIMT 编程：生成通道增益

按记录种子在 [0.5,1.5) 内抽取连续幅值因子。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_uniform_real_distribution_operator_call(const unsigned* tokens, const float* input,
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

__simd_vf__ inline void scale_uniform_real_distribution_operator_call_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_uniform_real_distribution_operator_call_tile(__gm__ float* input, __gm__ unsigned* tokens,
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
    scale_uniform_real_distribution_operator_call_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_random.md)
