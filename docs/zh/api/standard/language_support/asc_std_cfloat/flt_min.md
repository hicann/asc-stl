# FLT_MIN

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

头文件为 `<asc/std/cfloat>`。

`FLT_MIN` 给出 `float` 的最小正正规值。包括次正规数在内的最小正值见 `FLT_TRUE_MIN`。

## 声明

直接使用 `FLT_MIN`，不带括号。在 950PR 上，表达式的类型为 `float`。

## 约束说明

比较阈值取自目标浮点格式。位编码输入的布局见下方示例。

## 调用示例

### SIMT 编程：筛选可作正规分母的幅值

输入是已排除非有限值并清除符号位的 IEEE 754 幅值编码。每个线程判断分母能否以正规数表示。零及次正规分母进入另外的归一化路径。 在本次 950PR 配置下，输入 `[0x0, 0x1, 0x7fffff, 0x800000, 0x800001]` 得到 `[0, 0, 0, 1, 1]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_flt_min(const unsigned* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float boundary = static_cast<float>(FLT_MIN);
    constexpr auto encoding = asc::std::bit_cast<unsigned>(boundary);
    result[i] = magnitude_bits[i] >= encoding;
}
```

### SIMD 编程：保护正规化的正分母

每个向量核处理连续的 8 个非负 float。向量比较将小于 FLT_MIN 的值提升至该下限，然后写回供后续归一化。

```cpp
#include <asc/std/cfloat>
#include "c_api/asc_simd.h"

__simd_vf__ inline void tile_check_flt_min(__ubuf__ float* tile, float floor)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values, minimum, result;
    asc_loadalign(values, tile);
    asc_duplicate_scalar(minimum, floor, active);
    asc_max(result, values, minimum, active);
    asc_storealign(tile, result, active);
}

__global__ __vector__ void apply_check_flt_min(__gm__ float* input, __gm__ float* output)
{
    asc_init();
    const unsigned id = block_idx;
    const float floor = FLT_MIN;
    __ubuf__ float tile[8];
    asc_copy_gm2ub(tile, input + 8 * id, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    tile_check_flt_min(tile, floor);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * id, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
