# asc::std::ranges::iter_swap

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

头文件路径为：`<asc/std/iterator>`。

`asc::std::ranges::iter_swap`是交换两个迭代器所指元素的定制点对象：优先调用可发现的`iter_swap`，其次交换可解引用结果，再次逐元素`swap`。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 声明

`asc::std::ranges::iter_swap`是可调用对象。对象及其调用运算符由头文件提供，可通过公开名称查询其类型。

```cpp
namespace asc::std::ranges {
using iter_swap_object_type = decltype(::asc::std::ranges::iter_swap);
}
```

## 约束说明

- 接口可用于C++17及C++20；Device调用仍须满足所用迭代器和元素操作的调用位置要求。
- `iter_swap(i, j)`交换两迭代器所指元素；支持适用的自定义交换、解引用后交换及移动交换路径。
- 两个迭代器须可解引用，且对应元素满足实际选择交换路径的要求。

## 调用示例

### SIMD 编程：按迭代器能力处理分块

将两个相邻样本按升序排列，给较小值双倍权重。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [19]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace ranges_iter_swap_tile_simd_detail {
template<class It>
__aicore__ int score(It first)
{
    static_assert(asc::std::indirectly_swappable<It>);
    if (first[1] < first[0]) { asc::std::ranges::iter_swap(first, first + 1); }
    return 2 * first[0] + first[1];
}

__aicore__ int tile_score(int (&row)[4])
{
    return score(row);
}
}

__global__ __vector__ void ranges_iter_swap_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += ranges_iter_swap_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += ranges_iter_swap_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：按迭代器能力处理分块

将两个相邻样本按升序排列，给较小值双倍权重。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [10,9]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace ranges_iter_swap_tile_simt_detail {
template<class It>
CANN_ASC_STL_SIMT_API int score(It first)
{
    static_assert(asc::std::indirectly_swappable<It>);
    if (first[1] < first[0]) { asc::std::ranges::iter_swap(first, first + 1); }
    return 2 * first[0] + first[1];
}

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    return score(row);
}
}

__global__ void ranges_iter_swap_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = ranges_iter_swap_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
