# asc::std::atomic_fetch_add_explicit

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

`asc::std::atomic_fetch_add_explicit`原子加上操作数并返回修改前的值；内存序与地址空间须符合本页限制。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
namespace asc::std {
template<class T> T atomic_fetch_add_explicit(atomic<T>* object, T value, memory_order order) noexcept;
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
| `object` | 输入/输出 | 指向被读改写的原子对象的指针。 |
| `value` | 输入 | 加到原子对象当前值上的操作数；返回修改前的值。 |
| `order` | 输入 | 读改写所用内存序，决定本次操作的可见性顺序；可取memory_order各枚举值。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回修改前的值。 |

## 约束说明

- 本库允许 `atomic<bool>` 使用此扩展操作。写回值为原值与操作数的逻辑或结果。

- 原子操作可在Host和AI Core SIMT编程中调用；SIMT线程共享的原子对象须位于GM，并在并发访问前完成初始化。
- `object`须指向有效的[atomic](atomic.md)对象，其值类型须与模板参数`T`一致。
- 读改写返回操作前的值；不带内存序参数的形式使用`memory_order_seq_cst`。

## 调用示例

### SIMT 编程：预留紧凑输出的连续区间

线程 0 与线程 1 分两轮更新同一 GM 状态，前两项分别保留每轮更新前的值，末项是最终状态。输入 [4,3,5] 输出 [4,7,12]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_fetch_add_explicit_kernel(const int* input, int* output, void* storage)
{
    using Cell = asc::std::atomic<int>;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{input[0]};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = asc::std::atomic_fetch_add_explicit(cell, input[1], asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = asc::std::atomic_fetch_add_explicit(cell, input[2], asc::std::memory_order_relaxed);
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
