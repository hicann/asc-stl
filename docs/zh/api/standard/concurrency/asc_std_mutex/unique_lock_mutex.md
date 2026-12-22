# asc::std::unique_lock::mutex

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

头文件路径为：`<asc/std/mutex>`。

`asc::std::unique_lock::mutex`返回当前锁包装器引用的底层Lockable指针。

标准语义参考：[cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex)。

## 函数原型

所属类型：[`asc::std::unique_lock`](unique_lock.md)。

```cpp
// asc::std::unique_lock 类内的声明节选；模板形参和其他成员由所属类提供。
Mutex* mutex() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `Mutex *` | 返回关联锁对象的实际地址，与是否已加锁无关。未关联锁对象时返回 `nullptr`。 |

## 约束说明

- `unique_lock<Mutex>`的mutex_type，default/普通/defer/try/adopt构造、删除copy、move构造/赋值和析构。
- 有效状态上的lock/try_lock/unlock/swap/release/mutex/owns_lock/operator bool及非成员swap。
- 显式非抛Device Lockable域。
- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：利用绑定的槽位路由输出

用 mutex() 确认当前守卫绑定的槽位，同时检查默认构造的空守卫返回空指针。线程 0、1 各处理一个样本，按轮次向同一能量统计量累加平方值；其他线程参加块同步。输入 [3,4] 写出 [25,0]。

启动一个含 32 个线程的一维线程块。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace unique_lock_mutex_simt {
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
    asc::std::unique_lock<Slot> empty;
    if (writer.mutex() == &first && empty.mutex() == nullptr) {
        *total += value;
    }
}
}

__global__ void unique_lock_mutex_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = 0;
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    unique_lock_mutex_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            unique_lock_mutex_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD 编程：利用绑定的槽位路由输出

用 mutex() 确认当前守卫绑定的槽位，同时检查默认构造的空守卫返回空指针。一个矢量核的标量控制端按顺序汇总两个分块的有效元素数。输入 [3,4] 写出 [7,0]。

启动一个矢量核。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace unique_lock_mutex_simd {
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
    asc::std::unique_lock<Slot> empty;
    if (writer.mutex() == &first && empty.mutex() == nullptr) {
        *total += value;
    }
}
}

__global__ __vector__ void unique_lock_mutex_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, 0);
    output[0] = 0;
    output[1] = 0;
    unique_lock_mutex_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        unique_lock_mutex_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## 关联API

- [`asc::std::unique_lock`](unique_lock.md)
- [本头文件的接口列表](asc_std_mutex.md)
