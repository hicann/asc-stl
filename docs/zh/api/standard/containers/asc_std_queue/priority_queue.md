# asc::std::priority_queue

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

头文件路径为：`<asc/std/queue>`。

`asc::std::priority_queue`按比较优先级访问底层容器。

标准语义参考：[cppreference `queue`](https://en.cppreference.com/w/cpp/header/queue)。

## 声明

```cpp
namespace asc::std {
template<class T, class Container, class Compare> class priority_queue;
} // namespace asc::std
```

## 约束说明

- 显式指定T与Container，且T与Container::value_type一致。
- 第三个模板实参Compare可省略，默认比较等价于元素的小于比较，堆顶为最大元素；其准确类型通过value_compare查询，不假定等同于asc::std::less。
- 不提供独立allocator构造、uses_allocator特化、比较运算符或显式推导指引。
- Device使用的Container、元素操作及Compare须可在对应执行位置调用并满足其非抛出要求；Host的异常行为遵循所调用对象，未额外声明noexcept时不承诺不抛出。

## 调用示例

### SIMT

每线程调度最多 4 个分块。忽略编号 0；负编号取绝对值。本页按大编号优先派发。输出本次派发的首个编号；空行写 0。 三行 [2,5,0,3]、[0,0,0,0]、[-4,1,0,0] 的输出为 [5, 0, 4]。

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__global__ void dispatch_priority_queue(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    Tasks tasks;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            tasks.push(tile);
        } else if (tile < 0) {
            tasks.push(-tile);
        }
    }
    output[row] = tasks.empty() ? 0 : tasks.top();
}
```

### SIMD

每核读取 4 个有符号编号，按大编号优先选出首个有效工作，再把其编号广播给本行的 8 个消费分片。0 表示无任务，负编号取绝对值。输出按 32 字节对齐。三行 [2,5,0,3]、全 0 行、[-4,1,0,0] 各输出 8 个 5、0、4。

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>
#include "c_api/asc_simd.h"

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__simd_vf__ inline void fill_dispatch(__ubuf__ int* dst, int id)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t ids;
    asc_duplicate_scalar(ids, id, mask);
    asc_storealign(dst, ids, mask);
}

__global__ __vector__ void broadcast_priority_queue(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    Tasks tasks;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            tasks.push(tile);
        } else if (tile < 0) {
            tasks.push(-tile);
        }
    }
    __ubuf__ int ids[8];
    fill_dispatch(ids, tasks.empty() ? 0 : tasks.top());
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, ids, sizeof(ids));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_queue.md)
