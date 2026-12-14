# asc::std::atomic_char8_t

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

`asc::std::atomic_char8_t`把指定基础整数或布尔类型绑定到当前交付的原子类型别名。

该接口自C++20+ 模式起提供。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 声明

```cpp
namespace asc::std {
using atomic_char8_t = atomic<char8_t>;
} // namespace asc::std
```

## 约束说明

- 该别名从C++20开始提供，依赖语言内建类型`char8_t`。
- 该别名表示对应整数或字符类型的[atomic](atomic.md)对象；对象的构造和原子操作可在Host或AI Core SIMT编程中进行。
- SIMT线程共享的原子对象须放在GM中，并在并发访问前完成初始化；仅声明别名不访问存储。

## 调用示例

### SIMT 编程：归并最高分类标签

线程 0 和 1 提交各自分块的非负分类标签。比较交换循环只在新标签更高时更新当前值，失败时用读回值重新判断。输入 [4,9] 输出 [9]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_char8_t_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic_char8_t;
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
