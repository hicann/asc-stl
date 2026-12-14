# asc::std::int16_t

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

头文件路径为：`<asc/std/cstdint>`。

`asc::std::int16_t`是恰好 16 位的有符号整数，可表示从 `-32768` 到 `32767` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::int16_t;
}
```

## 约束说明

此别名要求平台提供恰好 16 位的整数类型。选用最小宽度类型 `int_least16_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：解码小端 PCM

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。把小端 PCM16 音频还原为有符号样本。输入为 `2 × count` 个字节，低字节在前。两个字节先合成非负 `int`，再按最高位恢复符号。字节对 `[00,80]`、`[34,12]`、`[FF,FF]`（十六进制）得到 `[-32768,4660,-1]`。

```cpp
#include <asc/std/cstdint>

__global__ void decode_audio_samples(const asc::std::uint8_t* little_endian, asc::std::int16_t* samples, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int word = int(little_endian[2 * i]) | (int(little_endian[2 * i + 1]) << 8);
    const int signed_value = word < 32768 ? word : word - 65536;
    samples[i] = static_cast<asc::std::int16_t>(signed_value);
}
```

### SIMD 编程：计算饱和的 PCM16 振幅

对解码后的有符号采样先截断到 −32767，再逐项取绝对值，以便用 `int16_t` 保存 −32768 对应的饱和振幅。输入块以 `[-32768,-7,0,9]` 开头时，输出开头为 `[32767,7,0,9]`。 启动核数等于完整块数，每个核处理 16 个连续元素。输入和输出各占每块 32 字节，使用独立、32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void audio_magnitudes_vf(__ubuf__ asc::std::int16_t* tile)
{
    unsigned lanes = 16;
    const auto active = asc_update_mask_b16(lanes);
    vector_int16_t values, result;
    asc_loadalign(values, tile);
    vector_int16_t constant;
    asc_duplicate_scalar(constant, asc::std::int16_t{-32767}, active);
    asc_max(values, values, constant, active);
    asc_abs(result, values, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void audio_magnitudes(__gm__ asc::std::int16_t* input, __gm__ asc::std::int16_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 16;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::int16_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    audio_magnitudes_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
