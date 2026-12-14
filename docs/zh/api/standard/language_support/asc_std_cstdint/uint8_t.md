# asc::std::uint8_t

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

`asc::std::uint8_t`是恰好 8 位的无符号整数，可表示从 `0` 到 `255` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::uint8_t;
}
```

## 约束说明

此别名要求平台提供恰好 8 位的整数类型。选用最小宽度类型 `uint_least8_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：拆出像素标志

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。每个描述字节的低 4 位是像素标志，高 4 位是版本号。用精确 8 位的无符号类型读取字节，并屏蔽高位。输入 `[0x00,0xAB,0xF0,0xFF]` 得到 `[0,11,0,15]`。

```cpp
#include <asc/std/cstdint>

__global__ void extract_low_flags(const asc::std::uint8_t* descriptors, asc::std::uint8_t* flags, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    flags[i] = static_cast<asc::std::uint8_t>(descriptors[i] & 0x0fu);
}
```

### SIMD 编程：反转压缩二值掩码

每个 `uint8_t` 包含八个有效位置，按位翻转整块掩码即可交换前景与背景。若一块的前四字节为 `[0x00,0xAA,0x81,0xFF]`，写出的前四字节为 `[0xFF,0x55,0x7E,0x00]`。 启动核数等于完整块数，每个核处理 32 个连续元素。输入和输出各占每块 32 字节，使用独立、32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void invert_bitmap_vf(__ubuf__ asc::std::uint8_t* tile)
{
    unsigned lanes = 32;
    const auto active = asc_update_mask_b8(lanes);
    vector_uint8_t values, result;
    asc_loadalign(values, tile);
    vector_uint8_t constant;
    asc_duplicate_scalar(constant, asc::std::uint8_t{0xff}, active);
    asc_xor(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void invert_bitmap(__gm__ asc::std::uint8_t* input, __gm__ asc::std::uint8_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 32;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::uint8_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    invert_bitmap_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
