# asc::std::align_val_t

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

头文件路径为：`<asc/std/new>`。

该枚举以字节为单位表示对齐值。全局 placement new 接收调用方提供的地址；调用方负责让该地址满足对象要求的对齐。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 声明

底层类型是编译器给出的size_t类型；这是ASC-STL自身的作用域枚举。

```cpp
namespace asc::std {
enum class align_val_t : __SIZE_TYPE__ {};
}
```

## 约束说明

- 对齐的字节数及存储容量须满足目标类型的要求。仅构造此枚举不会分配或对齐存储。

## 调用示例

### SIMD 编程：规划暂存区偏移

把非负有效载荷末尾向上对齐到 32 字节，然后检查能否容纳 16 字节的分块描述符。空间不足返回 -1。输入 [7,64,33,64] 输出 [32,-1]。

输入将各分块的两个 int 连续存放，输出每块一个结果；两者独立且首地址按 32 字节对齐。每个矢量核把最多 8 对输入一次搬入 UB，在本核处理记录后批量写回。11 个分块启动 2 个核，分别处理 8 对和 3 对，尾核只写 3 个结果。

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace align_val_t_tiles_simd_detail {
__aicore__ int process(int a, int b)
{
    const asc::std::align_val_t alignment{32};
    const int bytes = static_cast<int>(alignment);
    const int start = (a + bytes - 1) / bytes * bytes;
    return start <= b && b - start >= 16 ? start : -1;
}
}

__global__ __vector__ void align_val_t_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = align_val_t_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT 编程：规划暂存区偏移

把非负有效载荷末尾向上对齐到 32 字节，然后检查能否容纳 16 字节的分块描述符。空间不足返回 -1。输入 [7,64,33,64] 输出 [32,-1]。

每个 SIMT 线程处理一个分块，网格覆盖 tiles 个分块。 每个分块读取连续两个 int，所有局部记录均归该次调用所有。空输入只需传入 tiles = 0。

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace align_val_t_tiles_simt_detail {
CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    const asc::std::align_val_t alignment{32};
    const int bytes = static_cast<int>(alignment);
    const int start = (a + bytes - 1) / bytes * bytes;
    return start <= b && b - start >= 16 ? start : -1;
}
}

__global__ void align_val_t_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = align_val_t_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
