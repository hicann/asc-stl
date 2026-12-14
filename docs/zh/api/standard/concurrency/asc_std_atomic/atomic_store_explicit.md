# asc::std::atomic_store_explicit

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

`asc::std::atomic_store_explicit`按指定或默认内存序写入原子值；内存序与地址空间须符合本页限制。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
namespace asc::std {
template<class T> void atomic_store_explicit(atomic<T>* object, T value, memory_order order) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 原子对象存储的值类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `object` | 输入/输出 | 指向被写入值的原子对象的指针。 |
| `value` | 输入 | 写入原子对象的新值。 |
| `order` | 输入 | 写入所用内存序，决定本次写入对其他线程的可见性顺序；仅可取relaxed、release或seq_cst。 |

## 返回值说明

无返回值。

## 约束说明

- 原子操作可在Host和AI Core SIMT编程中调用；SIMT线程共享的原子对象须位于GM，并在并发访问前完成初始化。
- `object`须指向有效的[atomic](atomic.md)对象，其值类型须与模板参数`T`一致。
- 显式内存序须为`memory_order_relaxed`、`memory_order_release`或`memory_order_seq_cst`；不允许`memory_order_consume`、`memory_order_acquire`或`memory_order_acq_rel`。

## 调用示例

### SIMT 编程：发布最新的分块长度

新长度由发布者写入，另一线程在下一阶段读回；输出记录初始长度和更新后长度。输入 [3,8] 输出 [3,8]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_store_explicit_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = cell->load();
        asc::std::atomic_store_explicit(cell, input[1], asc::std::memory_order_release);
    }
    asc_syncthreads();
    if (lane == 1) {
        asc::std::atomic_store_explicit(cell, input[1], asc::std::memory_order_release);
        output[1] = cell->load(asc::std::memory_order_acquire);
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
