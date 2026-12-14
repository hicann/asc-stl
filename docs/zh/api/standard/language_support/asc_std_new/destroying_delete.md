# asc::std::destroying_delete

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

`asc::std::destroying_delete`是`destroying_delete_t`类型的常量对象，从C++17起可作为普通重载的标签实参使用。

## 声明

```cpp
namespace asc::std {
inline constexpr destroying_delete_t destroying_delete{};
} // namespace asc::std
```

## 约束说明

- 对象本身不持有资源，不执行销毁或释放操作。
- 此词汇不改变编译器的delete表达式或销毁型delete规则。

## 调用示例

### SIMD 编程：显式结束分块计数器的生命周期

完成函数接收 destroying_delete 标签并调用调用方存储中的计数器析构函数。析构函数将最后一个有效元素数写回局部槽位。输入 [4,3,2,1] 输出 [7,3]。

输入将各分块的两个 int 连续存放，输出每块一个结果；两者独立且首地址按 32 字节对齐。每个矢量核把最多 8 对输入一次搬入 UB，在本核处理记录后批量写回。11 个分块启动 2 个核，分别处理 8 对和 3 对，尾核只写 3 个结果。

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace destroying_delete_tiles_simd_detail {
struct Counter {
    int valid;
    int* committed;
    __aicore__ ~Counter() { *committed = valid; }
};
__aicore__ void finish(Counter* record, asc::std::destroying_delete_t)
{
    record->~Counter();
}

__aicore__ int process(int a, int b)
{
    int committed = 0;
    alignas(Counter) unsigned char storage[sizeof(Counter)];
    auto* counter = ::new (static_cast<void*>(storage)) Counter{a, &committed};
    counter->valid += b;
    finish(counter, asc::std::destroying_delete);
    return committed;
}
}

__global__ __vector__ void destroying_delete_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
        results[i] = destroying_delete_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT 编程：显式结束分块计数器的生命周期

完成函数接收 destroying_delete 标签并调用调用方存储中的计数器析构函数。析构函数将最后一个有效元素数写回局部槽位。输入 [4,3,2,1] 输出 [7,3]。

每个 SIMT 线程处理一个分块，网格覆盖 tiles 个分块。 每个分块读取连续两个 int，所有局部记录均归该次调用所有。空输入只需传入 tiles = 0。

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace destroying_delete_tiles_simt_detail {
struct Counter {
    int valid;
    int* committed;
    CANN_ASC_STL_SIMT_API ~Counter() { *committed = valid; }
};
CANN_ASC_STL_SIMT_API void finish(Counter* record, asc::std::destroying_delete_t)
{
    record->~Counter();
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    int committed = 0;
    alignas(Counter) unsigned char storage[sizeof(Counter)];
    auto* counter = ::new (static_cast<void*>(storage)) Counter{a, &committed};
    counter->valid += b;
    finish(counter, asc::std::destroying_delete);
    return committed;
}
}

__global__ void destroying_delete_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = destroying_delete_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::destroying_delete_t`](destroying_delete_t.md)
- [本头文件的接口列表](asc_std_new.md)
