# asc::std::int8_t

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

`asc::std::int8_t`是恰好 8 位的有符号整数，可表示从 `-128` 到 `127` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

引入系统`<stdint.h>`提供的同名整数类型；位宽由该类型的定义保证。

```cpp
namespace asc::std {
using ::int8_t;
}
```

## 约束说明

此别名要求平台提供恰好 8 位的整数类型。选用最小宽度类型 `int_least8_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：图像零点居中

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。将 8 位灰度像素减去零点 128，作为对称量化网络的输入。差值在 `int` 中计算，范围为 −128～127，因此可直接写入 `int8_t`。输入 `[0,127,128,255]` 时得到 `[-128,-1,0,127]`。

```cpp
#include <asc/std/cstdint>

__global__ void center_pixels(const asc::std::uint8_t* pixels, asc::std::int8_t* centered, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int value = int(pixels[i]) - 128;
    centered[i] = static_cast<asc::std::int8_t>(value);
}
```

### SIMD 编程：截断量化激活的负尾部

向量核在一组 int8 激活上逐项取输入与 −5 的较大值。输入块以 `[-128,-5,0,127]` 开头时，输出开头为 `[-5,-5,0,127]`。 启动核数等于完整块数，每个核处理 32 个连续元素。输入和输出各占每块 32 字节，使用独立、32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/cstdint>
#include "c_api/asc_simd.h"

__simd_vf__ inline void clip_floor_vf(__ubuf__ asc::std::int8_t* tile)
{
    unsigned lanes = 32;
    const auto active = asc_update_mask_b8(lanes);
    vector_int8_t values, result;
    asc_loadalign(values, tile);
    vector_int8_t constant;
    asc_duplicate_scalar(constant, asc::std::int8_t{-5}, active);
    asc_max(result, values, constant, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void clip_floor(__gm__ asc::std::int8_t* input, __gm__ asc::std::int8_t* output)
{
    asc_init();
    constexpr unsigned tile_size = 32;
    const auto offset = static_cast<asc::std::uint64_t>(block_idx) * tile_size;
    __ubuf__ asc::std::int8_t tile[tile_size];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    clip_floor_vf(tile);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
