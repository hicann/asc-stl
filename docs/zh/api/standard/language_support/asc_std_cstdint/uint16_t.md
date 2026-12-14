# asc::std::uint16_t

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

`asc::std::uint16_t`是恰好 16 位的无符号整数，可表示从 `0` 到 `65535` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::uint16_t;
}
```

## 约束说明

此别名要求平台提供恰好 16 位的整数类型。选用最小宽度类型 `uint_least16_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：打包 RGB565

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。把交错的 RGB888 压缩为 RGB565 像素。输入有 `3 × count` 个字节，每个输出 `uint16_t` 的高 5 位为红色、中间 6 位为绿色、低 5 位为蓝色。纯红、纯绿、纯蓝和白色依次得到 `0xF800`、`0x07E0`、`0x001F` 和 `0xFFFF`。

```cpp
#include <asc/std/cstdint>

__global__ void pack_rgb565(const asc::std::uint8_t* rgb, asc::std::uint16_t* packed, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pixel = rgb + 3 * i;
    const unsigned r = pixel[0] >> 3;
    const unsigned g = pixel[1] >> 2;
    const unsigned b = pixel[2] >> 3;
    packed[i] = static_cast<asc::std::uint16_t>((r << 11) | (g << 5) | b);
}
```

### SIMD 编程：提取 12 位传感器数据

每个 16 位采样字的低 12 位是原始强度，高 4 位是状态。按位与 `0x0FFF`，可一次清除一块采样中的状态位。若输入以 `[0xF012,0x0FFF,0x3000,0x1234]` 开头，输出以 `[18,4095,0,564]` 开头。 启动核数等于完整块数，每个核处理 16 个连续元素。输入和输出各占每块 32 字节，使用独立、32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void unpack_sensor12_vf(__ubuf__ asc::std::uint16_t* tile)
{
    unsigned lanes = 16;
    const auto active = asc_update_mask_b16(lanes);
    vector_uint16_t values, result;
    asc_loadalign(values, tile);
    vector_uint16_t constant;
    asc_duplicate_scalar(constant, asc::std::uint16_t{0x0fff}, active);
    asc_and(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void unpack_sensor12(__gm__ asc::std::uint16_t* input, __gm__ asc::std::uint16_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 16;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::uint16_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    unpack_sensor12_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
