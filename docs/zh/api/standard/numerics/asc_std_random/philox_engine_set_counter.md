# asc::std::philox_engine::set_counter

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

`asc::std::philox_engine::set_counter`设置计数器型随机数引擎的当前位置。

标准语义参考：[cppreference `random`](https://en.cppreference.com/w/cpp/header/random)。

## 函数原型

所属类型：[`asc::std::philox_engine`](philox_engine.md)。

```cpp
// asc::std::philox_engine 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr void set_counter(const asc::std::array<UIntType, WordCount>& counter) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `counter` | 输入 | 完整计数器字数组，长度为WordCount；按高位字到低位字传入，各字限制在WordSize位内，并重置块内输出位置。 |

## 返回值说明

无返回值。

## 约束说明

- 随机数引擎仅支持页面声明的无符号整数状态、种子和计数器形式。
- 不提供SeedSequence、流式输入输出或共享全局状态。
- 计数器定位的是输出块，而不是单个输出字。`philox4x32`每块产生4个32位输出；定位第`i`个输出时先设置块计数器`i/4`，再`discard(i%4)`。计数器数组按高位字在前传入，低64位块编号`b`对应`{0,0,b>>32,b&0xffffffff}`。`set_counter`丢弃已有块内缓存位置并保留种子产生的key。

## 调用示例

### SIMT 编程：按输出序号重放随机掩码

token 是从零开始的随机字序号，所有记录使用种子 7。Philox 每个计数块产生四个字，先定位块，再跳至块内的输出。 每个线程读取一条记录的 token 和输入值，将处理结果写到同一位置。

```cpp
#include <asc/std/random>

__global__ void process_philox_engine_set_counter(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::philox4x32;
    Engine engine(7);
    const auto block = token / Engine::word_count;
    engine.set_counter({0, 0, 0, block});
    engine.discard(token % Engine::word_count);
    const float gain = static_cast<float>(engine() & 1u);
    output[i] = value * gain;
}
```

### SIMD 编程：按输出序号重放随机掩码并应用于整块

token 是从零开始的随机字序号，所有记录使用种子 7。Philox 每个计数块产生四个字，先定位块，再跳至块内的输出。 每个向量核使用一个通道 token 生成共享增益，向量乘法处理该通道连续 8 个 float。

```cpp
#include <asc/std/random>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_philox_engine_set_counter_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void augment_philox_engine_set_counter_tile(__gm__ float* input, __gm__ unsigned* tokens,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const unsigned token = tokens[tile];
    using Engine = asc::std::philox4x32;
    Engine engine(7);
    const auto block = token / Engine::word_count;
    engine.set_counter({0, 0, 0, block});
    engine.discard(token % Engine::word_count);
    const float gain = static_cast<float>(engine() & 1u);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_philox_engine_set_counter_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

### Host 编程：从计数器恢复分块序列

Host 侧以完整序列为参照，验证先设置计数块再跳过块内输出的重放位置。

```cpp
#include <asc/std/random>

bool verify_example()
{
    asc::std::philox4x32 whole(7), tile(7);
    asc::std::uniform_real_distribution<float> uniform;
    whole.discard(5);
    tile.set_counter({0, 0, 0, 1});
    tile.discard(1);
    for (int i = 0; i < 7; ++i) {
        if (uniform(whole) != uniform(tile)) return false;
    }
    return true;
}
```

## 关联API

- [`asc::std::philox_engine`](philox_engine.md)
- [本头文件的接口列表](asc_std_random.md)
