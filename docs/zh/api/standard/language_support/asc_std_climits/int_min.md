# INT_MIN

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

头文件为 `<asc/std/climits>`。

`INT_MIN` 给出目标平台 `int` 可表示的最小整数值。

## 声明

直接使用 `INT_MIN`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

检测范围时可直接与 `INT_MIN` 比较。有符号整数的运算结果必须在运算类型的范围内。

## 调用示例

### SIMT 编程：成对最大池化

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。对连续的整数做步长为 2 的最大池化。一个线程负责一对输入，用 `INT_MIN` 初始化本地最大值，然后读两个元素。输入有 `2 × count` 项，输出有 `count` 项。输入 `[-8,-4,INT_MIN,INT_MIN,-3,1]` 得到 `[-4,INT_MIN,1]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void max_pool_pairs(const int* samples, int* pooled, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    int best = INT_MIN;
    for (unsigned j = 0; j < 2; ++j) {
        best = asc::std::max(best, samples[2 * i + j]);
    }
    pooled[i] = best;
}
```

### SIMD 编程：为整块屏蔽的得分填入下界

每个向量核处理连续的 8 个 `int` 得分。对选中的块，向量函数一次填满 `INT_MIN`，使该块在后续取最大值时贡献最小值。其余块直接从 GM 搬到 UB 再写回。输入和输出独立且按 32 字节对齐，各有 `8 × 核数` 项。启动两个核并选中块 1 时，前 8 项保持输入值，后 8 项为 `INT_MIN`。

```cpp
#include <asc/std/climits>
#include "c_api/asc_simd.h"

__simd_vf__ inline void mask_scores(__ubuf__ int* tile)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_int32_t scores;
    asc_duplicate_scalar(scores, INT_MIN, active);
    asc_storealign(tile, scores, active);
}

__global__ __vector__ void mask_score_tile(__gm__ int* input, __gm__ int* output, unsigned selected)
{
    asc_init();
    const unsigned tile_id = block_idx;
    __ubuf__ int tile[8];
    if (tile_id == selected) {
        mask_scores(tile);
        asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    } else {
        asc_copy_gm2ub(tile, input + tile_id * 8, sizeof(tile));
        asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    }
    asc_copy_ub2gm(output + tile_id * 8, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
