# asc::std::atomic_compare_exchange_weak_explicit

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

`asc::std::atomic_compare_exchange_weak_explicit`尝试比较并交换当前值，允许报告伪失败以适配重试循环；内存序与地址空间须符合本页限制。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
namespace asc::std {
template<class T> bool atomic_compare_exchange_weak_explicit(atomic<T>* object, T* expected, T desired, memory_order success, memory_order failure) noexcept;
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
| `object` | 输入/输出 | 指向存活且满足类型对齐的原子对象；本操作按指定内存序修改其原子状态。 |
| `expected` | 输入/输出 | 提供预期值或目标值的地址；比较失败时函数把观察到的当前原子值写入`*expected`；weak形式允许伪失败（值相等也可能返回`false`），strong形式不允许伪失败。 |
| `desired` | 输入 | 比较相等时写入原子对象的目标值。 |
| `success` | 输入 | 比较交换成功分支使用的内存序，约束交换写入的可见性顺序。 |
| `failure` | 输入 | 比较交换失败分支（仅读取）使用的内存序；不得为release或acq_rel，且不得强于success。 |
## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 完成交换时返回`true`；比较失败或伪失败（值相等也可能发生）时返回`false`。 |

## 约束说明

- 原子操作可在Host和AI Core SIMT编程中调用；SIMT线程共享的原子对象须位于GM，并在并发访问前完成初始化。
- `object`须指向有效的[atomic](atomic.md)对象，其值类型须与模板参数`T`一致。
- 比较失败时将观察到的当前值写回`expected`；调用方须提供可写且在调用期间有效的预期值对象。
- 两内存序参数形式的`failure`不得为`memory_order_release`或`memory_order_acq_rel`，且不得强于成功内存序。

## 调用示例

### SIMT 编程：认领待处理的分块

输入首项是当前分块状态。先用一个错误的预期值尝试认领，记录失败及实际状态，再用正确预期值改为已认领。输入 [2,7] 输出 [0,2,7]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_compare_exchange_weak_explicit_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        int expected = -1;
        output[0] = asc::std::atomic_compare_exchange_weak_explicit(cell, &expected, input[1], asc::std::memory_order_acq_rel, asc::std::memory_order_acquire);
        output[1] = expected;
        while (!asc::std::atomic_compare_exchange_weak_explicit(cell, &expected, input[1], asc::std::memory_order_acq_rel, asc::std::memory_order_acquire)) {}
        output[2] = cell->load();
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
