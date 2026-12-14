# asc::std::swap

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

头文件路径为：`<asc/std/mutex>`、`<asc/std/shared_mutex>`。

`asc::std::swap`交换两个锁包装器保存的锁与所有权状态。

标准语义参考：[cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex)。

## 函数原型

```cpp
namespace asc::std {
template<class Mutex>
void swap(unique_lock<Mutex>& left, unique_lock<Mutex>& right) noexcept;
}
```

以上由`<asc/std/mutex>`提供。

```cpp
namespace asc::std {
template<class Mutex>
void swap(shared_lock<Mutex>& left, shared_lock<Mutex>& right) noexcept;
}
```

以上由`<asc/std/shared_mutex>`提供。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Mutex` | 两个锁包装器关联的同一种底层互斥体类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入/输出 | 左侧锁包装器，其互斥体指针及所有权状态与right交换。 |
| `right` | 输入/输出 | 右侧锁包装器；两个对象及各自关联的底层互斥体在调用期间有效。 |

## 返回值说明

无返回值。只交换包装器的指针及所有权状态，不对底层互斥体执行加锁或解锁。

## 约束说明

- 可以交换空锁包装器或未持锁包装器；操作仅交换指针和所有权状态，不改变互斥体本身的锁定状态。
- 底层Mutex对象须在相应包装器持有期间存活，并支持该包装器对应执行位置上的Lockable或SharedLockable操作。

## 调用示例

### SIMT 编程：移交两个统计槽的所有权

非成员 swap 转移指针与拥有状态，next 随后负责原统计槽。shared_lock 的同名重载见[共享守卫交换](../asc_std_shared_mutex/shared_lock_swap.md)。线程 0、1 各处理一个样本，按轮次向同一能量统计量累加平方值；其他线程参加块同步。输入 [3,4] 写出 [25,0]。

启动一个含 32 个线程的一维线程块。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace swap_simt {
struct Slot {
    int* flag;
    CANN_ASC_STL_SIMT_API bool try_lock() noexcept
    {
        int expected = 0;
        return asc::std::atomic_ref<int>(*flag).compare_exchange_strong(expected, 1, asc::std::memory_order_acquire, asc::std::memory_order_relaxed);
    }
    CANN_ASC_STL_SIMT_API void lock() noexcept
    {
        while (!try_lock()) {}
    }
    CANN_ASC_STL_SIMT_API void unlock() noexcept
    {
        asc::std::atomic_ref<int>(*flag).store(0, asc::std::memory_order_release);
    }
};

CANN_ASC_STL_SIMT_API void update(Slot& first, Slot& second, int* total, int* count, int value)
{
    asc::std::unique_lock<Slot> writer(first);
    asc::std::unique_lock<Slot> next(second, asc::std::defer_lock);
    asc::std::swap(writer, next);
    if (next.mutex() == &first && next.owns_lock()) {
        *total += value;
    }
}
}

__global__ void swap_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = 0;
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    swap_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            swap_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD 编程：移交两个统计槽的所有权

非成员 swap 转移指针与拥有状态，next 随后负责原统计槽。shared_lock 的同名重载见[共享守卫交换](../asc_std_shared_mutex/shared_lock_swap.md)。一个矢量核的标量控制端按顺序汇总两个分块的有效元素数。输入 [3,4] 写出 [7,0]。

启动一个矢量核。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace swap_simd {
struct Slot {
    __gm__ int* flag;
    __aicore__ bool try_lock() noexcept
    {
        return asc_atomic_cas(flag, 0, 1) == 0;
    }
    __aicore__ void lock() noexcept
    {
        while (!try_lock()) {}
    }
    __aicore__ void unlock() noexcept
    {
        asc_atomic_exch(flag, 0);
    }
};

__aicore__ void update(Slot& first, Slot& second, __gm__ int* total, __gm__ int* count, int value)
{
    asc::std::unique_lock<Slot> writer(first);
    asc::std::unique_lock<Slot> next(second, asc::std::defer_lock);
    asc::std::swap(writer, next);
    if (next.mutex() == &first && next.owns_lock()) {
        *total += value;
    }
}
}

__global__ __vector__ void swap_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, 0);
    output[0] = 0;
    output[1] = 0;
    swap_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        swap_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_mutex.md)
