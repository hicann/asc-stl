# asc::std::atomic_flag_test_explicit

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

`asc::std::atomic_flag_test_explicit`按指定内存序读取原子标志。

该接口的可用位置为Host、AI Core SIMT编程。

标准语义参考：[cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic)。

## 函数原型

```cpp
namespace asc::std {
bool atomic_flag_test_explicit(const atomic_flag* object, memory_order order) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `object` | 输入 | 指向被读取的原子标志对象的指针。 |
| `order` | 输入 | 读取标志所用内存序，决定本次读取的可见性顺序；仅可取relaxed、consume、acquire或seq_cst。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 可在Host或AI Core SIMT编程中调用；SIMT线程共享的标志对象须位于GM，并在并发访问前完成初始化。
- `object`须指向有效的非volatile[atomic_flag](atomic_flag.md)对象。
- 内存序须为`memory_order_relaxed`、`memory_order_consume`、`memory_order_acquire`或`memory_order_seq_cst`；不允许`memory_order_release`或`memory_order_acq_rel`。

## 调用示例

### SIMT 编程：检查分块预留标志

两个线程分阶段使用同一标志。布尔输出中 0 为未预留，1 为已预留；末项为可以交给下个阶段的分块编号。输入 [8] 输出 [0,8]。

启动一个含 32 个线程的一维线程块。为 storage 提供容量与对齐分别满足 sizeof(Cell) 和 alignof(Cell) 的独立全局内存。payload 另有两个全局 int 槽位。线程 0 完成构造，所有线程同步后才访问对象。

```cpp
#include <asc/std/atomic>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

__global__ void atomic_flag_test_explicit_kernel(const int* input, int* output, void* storage, int* payload)
{
    using Cell = asc::std::atomic_flag;
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        ::new (storage) Cell{};
    }
    asc_syncthreads();
    auto* cell = static_cast<Cell*>(storage);
    if (lane == 0) {
        output[0] = asc::std::atomic_flag_test_explicit(cell, asc::std::memory_order_acquire);
        payload[0] = input[0];
        cell->test_and_set(asc::std::memory_order_release);
    }
    asc_syncthreads();
    if (lane == 1) {
        output[1] = asc::std::atomic_flag_test_explicit(cell, asc::std::memory_order_acquire) ? payload[0] : -1;
    }
    asc_syncthreads();
    if (lane == 0) {
        cell->~Cell();
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_atomic.md)
