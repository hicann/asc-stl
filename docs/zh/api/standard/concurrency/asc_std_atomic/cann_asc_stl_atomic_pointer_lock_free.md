# CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE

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

`CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE`报告对应原子类型是否始终使用无锁实现的能力等级。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

```cpp
#define CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE 0
```

## 约束说明

- 本宏固定为`0`；当前[atomic](atomic.md)不支持指针类型特化。
- 本宏是编译期常量，不执行原子操作；读取宏值不依赖对象地址空间。

## 调用示例

### SIMT 编程：累计紧凑输出长度

该常量为 0。示例以 atomic_uintptr_t 存放元素偏移，偏移是整数，不对指针对象执行原子操作。编译期检查本实现的无锁能力常量。两个分块各提交有效元素数，最终累加值作为下一块输出的元素偏移。输入 [5,7] 输出 [12]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void cann_asc_stl_atomic_pointer_lock_free_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic_uintptr_t;
    static_assert(CANN_ASC_STL_ATOMIC_POINTER_LOCK_FREE == 0);
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        cell->fetch_add(static_cast<typename Cell::value_type>(input[lane]), asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[0] = static_cast<int>(cell->load(asc::std::memory_order_relaxed));
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
