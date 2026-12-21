# asc::std::uniform_int_distribution::`operator()`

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

`asc::std::uniform_int_distribution::operator()`按`uniform_int_distribution`的可用运算符规则处理当前对象及操作数。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 函数原型

所属类型：[`asc::std::uniform_int_distribution`](uniform_int_distribution.md)。

### 原型1

```cpp
// asc::std::uniform_int_distribution 类内的声明节选；模板形参和其他成员由所属类提供。
template<class URng> constexpr result_type operator()(URng& generator) noexcept;
```

### 原型2

```cpp
// asc::std::uniform_int_distribution 类内的声明节选；模板形参和其他成员由所属类提供。
template<class URng> constexpr result_type operator()(URng& generator, const param_type& parameters) noexcept;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `URng` | 无符号均匀随机位生成器，提供result_type、min()、max()和无参调用。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `generator` | 输入/输出 | 产生随机位；调用会推进其状态。 |
| `parameters` | 输入 | 原型2使用的分布区间参数，覆盖本次取样所用参数；不改变分布对象保存的参数。 |

原型1使用对象当前保存的参数。

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `result_type` | 返回推进随机引擎后产生的下一个随机值。 |
| 原型2 | `result_type` | 返回推进随机引擎后产生的下一个随机值。 |

## 约束说明

整数分布要求 `a <= b`。构造参数时可开启断言检查，`a == b` 时始终返回 `a`。

生成器必须满足 `min() < max()`。此条件在编译期检查。

## 调用示例

### SIMT 编程：抽取离散增益档位

按记录种子在闭区间 [1,4] 抽取离散增益档位。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_uniform_int_distribution_operator_call(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_int_distribution<int>;
    Engine engine(token);
    Distribution distribution(1, 4);
    const float gain = static_cast<float>(distribution(engine));
    output[i] = value * gain;
}
```

### SIMD 编程：抽取离散增益档位并应用于整块

按记录种子在闭区间 [1,4] 抽取离散增益档位。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_uniform_int_distribution_operator_call_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_uniform_int_distribution_operator_call_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_int_distribution<int>;
    Engine engine(token);
    Distribution distribution(1, 4);
    const float gain = static_cast<float>(distribution(engine));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_uniform_int_distribution_operator_call_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [`asc::std::uniform_int_distribution`](uniform_int_distribution.md)
- [本头文件的接口列表](asc_std_random.md)
