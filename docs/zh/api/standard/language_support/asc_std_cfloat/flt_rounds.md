# FLT_ROUNDS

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

`FLT_ROUNDS` 给出浮点加法的舍入方向，类型为 int。0 表示向零，1 表示取最近值，2 表示向正无穷，3 表示向负无穷，−1 表示无法确定。

## 声明

直接使用 `FLT_ROUNDS`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

平台可通过编译器内建操作读取舍入模式；需要这一信息时直接读取宏值，不要求它是编译期常量。

## 调用示例

### SIMD 编程：选择量化舍入补偿表

每组输入包含两张表，每张表为八个 `int`。第一张供取最近值的舍入模式使用，第二张是其他模式或舍入方向未知时的备用表。每个向量核根据 `FLT_ROUNDS` 选择一张表，将 32 字节补偿系数从 GM 经 UB 搬到输出，供下一阶段使用。输入和输出按 32 字节对齐，每组启动一个核。本次 950PR 上 `FLT_ROUNDS` 为 `1`，输出等于第一张表。

```cpp
#include <asc/std/cfloat>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_rounding_table(__gm__ int* tables, __gm__ int* output, unsigned groups)
{
    asc_init();
    const unsigned group = block_idx;
    if (group >= groups) {
        return;
    }
    const unsigned offset = FLT_ROUNDS == 1 ? 0 : 8;
    __ubuf__ int selected[8];
    asc_copy_gm2ub(selected, tables + 16 * static_cast<unsigned long long>(group) + offset, sizeof(selected));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * static_cast<unsigned long long>(group), selected, sizeof(selected));
    asc_sync();
}
```

### SIMT 编程：核验每个通道的舍入要求

量化前，每个线程检查一个通道要求的舍入方向。若当前方向已知且与要求相同，写出 1，否则写出 0。本次配置下，输入 `[-1, 0, 1, 2]` 得到 `[0, 0, 1, 0]`。

```cpp
#include <asc/std/cfloat>

__global__ void validate_rounding_modes(const int* requested, int* matches, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        const int rounding = FLT_ROUNDS;
        matches[i] = rounding >= 0 && requested[i] == rounding;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
