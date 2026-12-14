# UCHAR_MAX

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

头文件路径为：`<asc/std/climits>`。

`UCHAR_MAX` 给出 `unsigned char` 可表示的最大整数值。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `UCHAR_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

转换到无符号类型时，结果按该类型的取值个数取模。把最大值加一再转回该类型会得到零。

## 调用示例

### SIMD 编程：反转透明度通道

反转 8 位透明度通道。每个向量核处理 32 个连续的 `unsigned char`。先把 `UCHAR_MAX` 广播到向量寄存器，再逐通道与输入相减。两个 GM 缓冲区独立、32 字节对齐，并各含 `32 × 核数` 个元素。若一块的前四项是 `[0,127,128,255]`，写出的前四项为 `[255,128,127,0]`。

```cpp
#include <asc/std/climits>
#include "c_api/asc_simd.h"

__simd_vf__ inline void invert_alpha(__ubuf__ unsigned char* tile)
{
    unsigned count = 32;
    vector_bool active = asc_update_mask_b8(count);
    vector_uint8_t pixels, white, result;
    asc_loadalign(pixels, tile);
    asc_duplicate_scalar(white, static_cast<unsigned char>(UCHAR_MAX), active);
    asc_sub(result, white, pixels, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void invert_alpha_tiles(__gm__ unsigned char* input, __gm__ unsigned char* output)
{
    asc_init();
    __ubuf__ unsigned char tile[32];
    const auto offset = block_idx * sizeof(tile);
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    invert_alpha(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

### SIMT 编程：合并逐像素的曝光补偿

输入像素为 8 位无符号值，`correction` 是逐像素计算的 16 位有符号补偿。每个线程处理一个像素，加法在 `int` 中进行，结果按 `[0,UCHAR_MAX]` 限幅。输入和输出各有 `count` 项，启动一维网格覆盖这些像素。像素 `[10,250,40]` 加补偿 `[-15,12,2]` 得到 `[0,255,42]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void adjust_exposure(const unsigned char* pixels, const short* correction,
                                unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        const int corrected = int(pixels[i]) + correction[i];
        output[i] = static_cast<unsigned char>(asc::std::clamp(corrected, 0, int(UCHAR_MAX)));
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
