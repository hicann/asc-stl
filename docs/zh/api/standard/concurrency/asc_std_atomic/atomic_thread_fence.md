# asc::std::atomic_thread_fence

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

`asc::std::atomic_thread_fence`在指定作用域建立原子内存操作的线程间顺序约束。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
namespace asc::std {
void atomic_thread_fence(memory_order order) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `order` | 输入 | 围栏的内存序；为当前线程建立原子访问间的顺序约束，如acquire、release或seq_cst。 |

## 返回值说明

无返回值。

## 约束说明

- atomic_thread_fence：Host支持全部标准memory_order。
- Device纯SIMT支持relaxed/release，release为编译器屏障+asc_threadfence。

## 调用示例

### SIMT 编程：发布或汇总分块状态

此纯 SIMT 示例使用 relaxed 编译器屏障和 release 设备栅栏；获取操作附着在消费者对就绪位的加载上。线程 0 写入部分和后发布就绪位，线程 1 检查就绪状态后读取并合并数据。输入 [6,3] 输出 [9]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。payload 另有两个全局 int 槽位。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_thread_fence_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{0};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        asc::std::atomic_thread_fence(asc::std::memory_order_relaxed);
        payload[0] = input[0];
        asc::std::atomic_thread_fence(asc::std::memory_order_release);
        cell->store(1, asc::std::memory_order_relaxed);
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
