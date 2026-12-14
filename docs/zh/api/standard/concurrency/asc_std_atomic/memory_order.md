# asc::std::memory_order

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

头文件路径为：`<asc/std/atomic>`。

`asc::std::memory_order`列出原子操作可用的内存顺序。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

以下给出枚举值所属的完整枚举声明；各名称均为`asc::std`命名空间中的枚举值。

```cpp
namespace asc::std {
enum memory_order {
    memory_order_relaxed, memory_order_consume, memory_order_acquire,
    memory_order_release, memory_order_acq_rel, memory_order_seq_cst
};
}
```

## 约束说明

- 提供全部标准枚举值。
- Device侧consume内存序加强为acquire。

## 调用示例

### SIMT 编程：发布或汇总分块状态

线程 0 写入部分和后发布就绪位，线程 1 检查就绪状态后读取并合并数据。输入 [6,3] 输出 [9]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。payload 另有两个全局 int 槽位。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void memory_order_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        constexpr asc::std::memory_order publish = asc::std::memory_order_release;
        payload[0] = input[0];
        cell->store(1, publish);
    }
    asc_syncthreads();
    if (lane == 1) {
        const int ready = cell->load(asc::std::memory_order_acquire);
        output[0] = ready ? payload[0] + input[1] : -1;
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
