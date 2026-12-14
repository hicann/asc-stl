# asc::std::int32_t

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

`asc::std::int32_t`是恰好 32 位的有符号整数，可表示从 `-2147483648` 到 `2147483647` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::int32_t;
}
```

## 约束说明

此别名要求平台提供恰好 32 位的整数类型。选用最小宽度类型 `int_least32_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：计算双通道点积

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。每个线程计算两个双通道 int8 向量的点积。输入以 `[a0,a1,b0,b1]` 存放，包含 `4 × count` 项。用 `int32_t` 保存乘积之和，避免按 8 位写回时截断。输入组 `[127,127,127,127]` 和 `[-128,127,127,-128]` 分别得到 `32258` 和 `-32512`。

```cpp
#include <asc/std/cstdint>

__global__ void dot_channel_pairs(const asc::std::int8_t* channels, asc::std::int32_t* dots, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto group = channels + 4 * i;
    dots[i] = static_cast<asc::std::int32_t>(group[0]) * group[2]
            + static_cast<asc::std::int32_t>(group[1]) * group[3];
}
```

### SIMD 编程：为整块累加值校正零点

对连续的 32 位累加值统一加 3。调用方保证输入最多为 `INT32_MAX - 3`，使每个结果都可表示。输入块以 `[-10,0,12,40]` 开头时，输出开头为 `[-7,3,15,43]`。 启动核数等于完整块数，每个核处理 8 个连续元素。输入和输出各占每块 32 字节，使用独立、32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void shift_score_zero_vf(__ubuf__ asc::std::int32_t* tile)
{
    unsigned lanes = 8;
    const auto active = asc_update_mask_b32(lanes);
    vector_int32_t values, result;
    asc_loadalign(values, tile);
    asc_add_scalar(result, values, 3, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void shift_score_zero(__gm__ asc::std::int32_t* input, __gm__ asc::std::int32_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::int32_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    shift_score_zero_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
