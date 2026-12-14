# asc::std::unique_lock::unique_lock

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

`asc::std::unique_lock::unique_lock`按本页所列构造形态初始化`unique_lock`对象。

标准语义参考：[cppreference `mutex`](https://en.cppreference.com/w/cpp/header/mutex)。

## 函数原型

### 原型1

```cpp
explicit unique_lock(Mutex& mutex);
```

### 原型2

```cpp
unique_lock(Mutex& mutex, adopt_lock_t tag) noexcept;
```

### 原型3

```cpp
unique_lock(Mutex& mutex, defer_lock_t tag) noexcept;
```

### 原型4

```cpp
unique_lock(Mutex& mutex, try_to_lock_t tag);
```

### 原型5

```cpp
unique_lock(unique_lock<Mutex>&& mutex) noexcept;
```

### 原型6

```cpp
constexpr unique_lock() noexcept;
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被关联的互斥体对象；构造时对其加锁，锁所有权由本对象持有。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 当前线程已持有锁的互斥体对象；构造后由本对象接管该锁所有权。 |
| `tag` | 输入 | adopt_lock_t标记，写作asc::std::adopt_lock；表示接管调用线程已持有的锁。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被关联但不在构造时加锁的互斥体对象；构造后尚未持有锁。 |
| `tag` | 输入 | defer_lock_t标记，写作asc::std::defer_lock；表示暂不加锁。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 尝试加锁的互斥体对象；构造时以try_lock非阻塞地尝试取得锁。 |
| `tag` | 输入 | try_to_lock_t标记，写作asc::std::try_to_lock；表示尝试加锁而不阻塞。 |

### 原型5的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被移动构造的另一unique_lock对象；移动后其不再关联互斥体、不持有锁。 |

### 原型6的参数

无参数。

## 返回值说明

无返回值。

## 约束说明

- `unique_lock<Mutex>`的mutex_type，default/普通/defer/try/adopt构造、删除copy、move构造/赋值和析构。
- 有效状态上的lock/try_lock/unlock/swap/release/mutex/owns_lock/operator bool及非成员swap。
- 显式非抛Device Lockable域。
- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：按处理阶段构造守卫

守卫依次展示默认、直接获取、移动、延迟、接管和尝试获取六种构造。线程 0、1 各处理一个样本，按轮次向同一能量统计量累加平方值；其他线程参加块同步。输入 [3,4,0] 写出 [25,2]。第三项为 1 表示调度器已预留第二个槽。输入 [3,4,1] 写出 [25,0]。第二项累计成功获取第二个槽位的次数。

启动一个含 32 个线程的一维线程块。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace unique_lock_unique_lock_simt {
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
    using Guard = asc::std::unique_lock<Slot>;
    Guard spare;
    {
        Guard direct(first);
        Guard moved(asc::std::move(direct));
        *total += value;
    }
    Guard deferred(first, asc::std::defer_lock);
    deferred.lock();
    deferred.unlock();
    first.lock();
    Guard adopted(first, asc::std::adopt_lock);
    Guard attempted(second, asc::std::try_to_lock);
    if (!spare && attempted) {
        *count += 1;
    }
}
}

__global__ void unique_lock_unique_lock_tile_simt(const int* input, int* output, int* flags)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        flags[0] = 0;
        flags[1] = input[2];
        output[0] = 0;
        output[1] = 0;
    }
    asc_syncthreads();
    unique_lock_unique_lock_simt::Slot first{flags}, second{flags + 1};
    for (unsigned worker = 0; worker < 2; ++worker) {
        if (lane == worker) {
            const int sample = input[lane];
            unique_lock_unique_lock_simt::update(first, second, output, output + 1, sample * sample);
        }
        asc_syncthreads();
    }
}
```

### SIMD 编程：按处理阶段构造守卫

守卫依次展示默认、直接获取、移动、延迟、接管和尝试获取六种构造。一个矢量核的标量控制端按顺序汇总两个分块的有效元素数。输入 [3,4,0] 写出 [7,2]。第三项为 1 表示调度器已预留第二个槽。输入 [3,4,1] 写出 [7,0]。第二项累计成功获取第二个槽位的次数。

启动一个矢量核。 `flags` 指向可容纳两个对齐 int 的独立全局缓冲区，`output` 至少有两个 int；两个调用方使用的锁适配器操作相同的标志字。

```cpp
#include <asc/std/mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace unique_lock_unique_lock_simd {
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
    using Guard = asc::std::unique_lock<Slot>;
    Guard spare;
    {
        Guard direct(first);
        Guard moved(asc::std::move(direct));
        *total += value;
    }
    Guard deferred(first, asc::std::defer_lock);
    deferred.lock();
    deferred.unlock();
    first.lock();
    Guard adopted(first, asc::std::adopt_lock);
    Guard attempted(second, asc::std::try_to_lock);
    if (!spare && attempted) {
        *count += 1;
    }
}
}

__global__ __vector__ void unique_lock_unique_lock_tile_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* flags)
{
    asc_atomic_exch(flags, 0);
    asc_atomic_exch(flags + 1, input[2]);
    output[0] = 0;
    output[1] = 0;
    unique_lock_unique_lock_simd::Slot first{flags}, second{flags + 1};
    for (unsigned tile = 0; tile < 2; ++tile) {
        unique_lock_unique_lock_simd::update(first, second, output, output + 1, input[tile]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_mutex.md)
