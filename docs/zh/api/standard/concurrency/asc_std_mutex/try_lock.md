# asc::std::try_lock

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

`asc::std::try_lock`依次尝试获取多把调用方提供的锁，并返回失败位置。

标准语义参考：[cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex)。

## 函数原型

```cpp
namespace asc::std {
template<class... Mutexes> int try_lock(Mutexes&... mutexes);
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Mutexes...` | 两个或更多满足当前执行位置Lockable要求且操作不抛出的互斥体类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutexes...` | 输入/输出 | 按尝试顺序给出的有效互斥体对象；失败时回滚本次调用已取得的锁，原先由其他参与者持有的锁不受影响。 |

## 返回值说明

返回int。全部获取成功时为-1；失败时返回首个获取失败互斥体的零基索引，并释放本次调用此前已取得的全部锁。

## 约束说明

- 参数包至少包含两个Mutex对象，每个对象须支持适用执行位置上的try_lock()和unlock()，且这些操作不抛出异常；失败时释放本次调用已取得的锁。

- 两个及以上显式非抛Device Lockable的asc::std::try_lock：按参数顺序尝试，成功返回-1，失败返回零基索引并回滚此前已获得的全部锁。
- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：同时尝试认领两个输出槽

两个槽位都可用时返回 -1；第二个槽忙时返回 1，并回退第一个槽的预留。线程 0、1 各处理一个样本，按轮次向同一能量统计量累加平方值；其他线程参加块同步。输入 [3,4,0] 写出 [25,0]。第三项为 1 表示调度器已预留第二个槽。输入 [3,4,1] 写出 [0,4]。失败时将首个未获得槽位的索引加一累计到第二项。

启动一个含 32 个线程的一维线程块。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace try_lock_simt {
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
    const int index = asc::std::try_lock(first, second);
    if (index == -1) {
        *total += value;
        second.unlock();
        first.unlock();
    } else {
        *count += index + 1;
    }
}
}

__global__ void try_lock_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = input[2];
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    try_lock_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            try_lock_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD 编程：同时尝试认领两个输出槽

两个槽位都可用时返回 -1；第二个槽忙时返回 1，并回退第一个槽的预留。一个矢量核的标量控制端按顺序汇总两个分块的有效元素数。输入 [3,4,0] 写出 [7,0]。第三项为 1 表示调度器已预留第二个槽。输入 [3,4,1] 写出 [0,4]。失败时将首个未获得槽位的索引加一累计到第二项。

启动一个矢量核。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace try_lock_simd {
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
    const int index = asc::std::try_lock(first, second);
    if (index == -1) {
        *total += value;
        second.unlock();
        first.unlock();
    } else {
        *count += index + 1;
    }
}
}

__global__ __vector__ void try_lock_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, input[2]);
    output[0] = 0;
    output[1] = 0;
    try_lock_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        try_lock_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_mutex.md)
