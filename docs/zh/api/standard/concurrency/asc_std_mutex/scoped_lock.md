# asc::std::scoped_lock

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

`asc::std::scoped_lock`按对象生命周期管理调用方提供的锁。

标准语义参考：[cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex)。

## 声明

### 原型1

```cpp
namespace asc::std {
template<class ...MutexTypes> class scoped_lock;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class Mutex> class scoped_lock<Mutex>;
} // namespace asc::std
```

## 约束说明

- Device自旋等待须保证锁持有者能并发推进；不能由等待者持续占用同一调度组而阻止持有者执行。自定义Mutex须满足相应执行模型的前进保证。

- 所有特化都禁止复制构造和复制赋值。`scoped_lock<>` 不持有锁。
- 普通构造时，单锁形式调用 `lock()`，多锁形式依次调用 `try_lock()`，失败时释放本次已取得的锁并重试。各锁必须互不相同，多锁形式的 `try_lock()` 须不抛出异常。
- 使用 `adopt_lock` 时，调用方须已持有全部传入的锁。析构时对所持的每个锁调用 `unlock()`。
- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：共同预留统计和计数槽

无参数、单槽、双槽以及接管两个已持有槽位的构造形式分别用于不同阶段。线程 0、1 各处理一个样本，按轮次向同一能量统计量累加平方值；其他线程参加块同步。输入 [3,4] 写出 [28,2]。第二项记录已完成的批次；每轮把累计批次数加入总量。

启动一个含 32 个线程的一维线程块。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace scoped_lock_simt {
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
    asc::std::scoped_lock<> no_slots;
    {
        asc::std::scoped_lock<Slot> one(first);
        *total += value;
    }
    if (asc::std::try_lock(first, second) == -1) {
        asc::std::scoped_lock<Slot, Slot> both(asc::std::adopt_lock, first, second);
        *count += 1;
    }
    {
        asc::std::scoped_lock<Slot, Slot> both(first, second);
        *total += *count;
    }
}
}

__global__ void scoped_lock_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = 0;
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    scoped_lock_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            scoped_lock_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD 编程：共同预留统计和计数槽

无参数、单槽、双槽以及接管两个已持有槽位的构造形式分别用于不同阶段。一个矢量核的标量控制端按顺序汇总两个分块的有效元素数。输入 [3,4] 写出 [10,2]。第二项记录已完成的批次；每轮把累计批次数加入总量。

启动一个矢量核。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace scoped_lock_simd {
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
    asc::std::scoped_lock<> no_slots;
    {
        asc::std::scoped_lock<Slot> one(first);
        *total += value;
    }
    if (asc::std::try_lock(first, second) == -1) {
        asc::std::scoped_lock<Slot, Slot> both(asc::std::adopt_lock, first, second);
        *count += 1;
    }
    {
        asc::std::scoped_lock<Slot, Slot> both(first, second);
        *total += *count;
    }
}
}

__global__ __vector__ void scoped_lock_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, 0);
    output[0] = 0;
    output[1] = 0;
    scoped_lock_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        scoped_lock_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_mutex.md)
