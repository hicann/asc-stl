# asc::std::atomic::is_always_lock_free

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

`asc::std::atomic::is_always_lock_free`表示当前原子类型的操作是否始终无锁。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

所属类型：[`asc::std::atomic`](atomic.md)。

```cpp
// asc::std::atomic 类内的声明节选；模板形参和其他成员由所属类提供。
static constexpr bool is_always_lock_free = true;
```

## 约束说明

- 对于[atomic](atomic.md)支持的`T`，此静态常量的值为`true`，查询它不需要创建原子对象。
- 该常量只报告无锁属性；原子操作的调用位置及对象存储条件见所属类型。

## 调用示例

### SIMT 编程：维护分块有效元素数

两个分块向同一已初始化的计数器提交有效元素数。输入 [2,3,5] 输出 [10]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_is_always_lock_free_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    static_assert(Cell::is_always_lock_free);
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane < 2) {
        cell->fetch_add(input[lane + 1], asc::std::memory_order_relaxed);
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

- [`asc::std::atomic`](atomic.md)
- [本头文件的接口列表](asc_std_atomic.md)
