# CANN_ASC_STL_ATOMIC_CHAR8_T_LOCK_FREE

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

`CANN_ASC_STL_ATOMIC_CHAR8_T_LOCK_FREE`报告对应原子类型是否始终使用无锁实现的能力等级。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

```cpp
#define CANN_ASC_STL_ATOMIC_CHAR8_T_LOCK_FREE 2
```

## 约束说明

- 本宏固定为`2`，表示对应整数或字符原子类型始终采用无锁实现。
- 本宏是编译期常量；对应原子类型的语言条件、操作调用位置与GM存储要求见[atomic](atomic.md)。
- 宏在C++17中也有定义；对应的[atomic_char8_t](atomic_char8_t.md)类型别名从C++20开始提供。

## 调用示例

### SIMT 编程：归并最高分类标签

该宏在 C++17 和 C++20 都有定义；示例以 atomic_uchar 处理两个标准都支持的单字节标签。atomic_char8_t 的独立示例使用 C++20。编译期检查本实现的无锁能力常量。线程 0 和 1 提交各自分块的非负分类标签。比较交换循环只在新标签更高时更新当前值，失败时用读回值重新判断。输入 [4,9] 输出 [9]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void cann_asc_stl_atomic_char8_t_lock_free_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic_uchar;
    static_assert(CANN_ASC_STL_ATOMIC_CHAR8_T_LOCK_FREE == 2);
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        const auto code = static_cast<typename Cell::value_type>(input[lane]);
        auto seen = cell->load(asc::std::memory_order_relaxed);
        while (seen < code && !cell->compare_exchange_weak(seen, code, asc::std::memory_order_relaxed)) {}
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
