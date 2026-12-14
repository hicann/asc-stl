# asc::std::iter_move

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

`asc::std::iter_move`按迭代器定制规则取得可移动的引用或值。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 声明

`asc::std::iter_move`是已初始化的常量可调用对象，以`asc::std::iter_move(iterator)`调用。实现类不作为公开类型；下列object_type只是查询示例别名。

```cpp
using object_type = decltype(asc::std::iter_move);
```

优先调用ADL发现的定制iter_move；否则，解引用为左值时取得其移动引用，其他情况下返回相应的解引用结果。

## 约束说明

- 迭代器须可解引用，定制或回退表达式须有效；定制可以返回与普通解引用不同的可移动结果类型。
- 返回引用时仍借用原元素存储；本操作不延长存储寿命，也不单独保证后续移动构造已发生。

## 调用示例

### SIMD 编程：按迭代器能力处理分块

使用对应的关联类型或间接读取操作取得首尾样本之和。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [12]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace iter_move_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    asc::std::iter_rvalue_reference_t<int*> value = asc::std::iter_move(row);
    return value + row[3];
}
}

__global__ __vector__ void iter_move_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += iter_move_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += iter_move_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：按迭代器能力处理分块

使用对应的关联类型或间接读取操作取得首尾样本之和。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [9,3]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace iter_move_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    asc::std::iter_rvalue_reference_t<int*> value = asc::std::iter_move(row);
    return value + row[3];
}
}

__global__ void iter_move_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = iter_move_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
