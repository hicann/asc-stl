# asc::std::shared_lock::shared_lock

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

头文件路径为：`<asc/std/shared_mutex>`。

`asc::std::shared_lock::shared_lock` 可以创建空的锁管理对象，也可以关联互斥对象并选择立即加锁、延迟加锁、尝试加锁或接管已有共享锁。移动构造会接管源对象的状态。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

### 原型1

```cpp
explicit shared_lock(Mutex& mutex);
```

### 原型2

```cpp
shared_lock(Mutex& mutex, adopt_lock_t tag) noexcept;
```

### 原型3

```cpp
shared_lock(Mutex& mutex, defer_lock_t tag) noexcept;
```

### 原型4

```cpp
shared_lock(Mutex& mutex, try_to_lock_t tag);
```

### 原型5

```cpp
shared_lock(shared_lock<Mutex>&& other) noexcept;
```

### 原型6

```cpp
shared_lock() noexcept = default;
```

该类禁止拷贝构造。

```cpp
shared_lock(const shared_lock&) = delete;
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被关联的共享互斥体对象；构造时对其加共享锁，锁所有权由本对象持有。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 当前线程已持有共享锁的共享互斥体对象；构造后由本对象接管该锁所有权。 |
| `tag` | 输入 | adopt_lock_t标记，写作asc::std::adopt_lock；表示接管调用线程已持有的共享锁。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被关联但不在构造时加锁的共享互斥体对象；构造后尚未持有锁。 |
| `tag` | 输入 | defer_lock_t标记，写作asc::std::defer_lock；表示暂不加锁。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 尝试加共享锁的共享互斥体对象；构造时以try_lock_shared非阻塞地尝试取得锁。 |
| `tag` | 输入 | try_to_lock_t标记，写作asc::std::try_to_lock；表示尝试加锁而不阻塞。 |

### 原型5的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入/输出 | 被移动构造的另一shared_lock对象；移动后其不再关联互斥体、不持有锁。 |

### 原型6的参数

无参数。

## 返回值说明

无返回值。

## 约束说明

直接构造可等待可用的共享锁，defer_lock 仅关联对象，try_to_lock 只尝试一次。adopt_lock 需要调用线程已持有共享锁且可将管理职责交给本包装器。移动构造后源为空。 Host、AI Core SIMD 和 SIMT 可使用包装器；Kernel 中实际调用的 Mutex 成员必须支持当前设备模式，且设备路径不能抛异常。

## 调用示例

### SIMT 编程：选择配置守卫的初始状态

直接构造和移动构造转交主配置。延迟获取、接管和单次尝试构造分别展示另外三种进入读阶段的方式，默认构造保留一个空守卫。线程 0 和 1 分别读取同一系数，缩放各自样本。输入 [3,4,2,0] 输出 [6,8,0,0]。输入 [3,4,2,1] 输出 [3,4,0,-1]。

使用一个含 32 个线程的一维线程块。 `state` 为两个对齐 int 的独立全局存储。状态为 -1 表示已为写者预留，非负数表示读者数。本例只读取配置，输出末两项记录所有守卫退出后的状态。

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace shared_lock_shared_lock_coeff_simt_detail {
struct Readers {
    int* state;
    CANN_ASC_STL_SIMT_API bool try_lock_shared() noexcept
    {
        asc::std::atomic_ref<int> count(*state);
        int observed = count.load(asc::std::memory_order_relaxed);
        while (observed >= 0) {
            if (count.compare_exchange_strong(observed, observed + 1,
                                              asc::std::memory_order_acquire,
                                              asc::std::memory_order_relaxed)) {
                return true;
            }
        }
        return false;
    }
    CANN_ASC_STL_SIMT_API void lock_shared() noexcept
    {
        while (!try_lock_shared()) {}
    }
    CANN_ASC_STL_SIMT_API void unlock_shared() noexcept
    {
        asc::std::atomic_ref<int>(*state).fetch_sub(1, asc::std::memory_order_release);
    }
};

CANN_ASC_STL_SIMT_API int calibrated(Readers& primary, Readers& spare, const int* coefficient, int sample)
{
    using Guard = asc::std::shared_lock<Readers>;
    Guard empty;
    Guard direct(primary);
    Guard moved(asc::std::move(direct));
    Guard deferred(primary, asc::std::defer_lock);
    deferred.lock();
    primary.lock_shared();
    Guard adopted(primary, asc::std::adopt_lock);
    Guard tried(spare, asc::std::try_to_lock);
    return !empty && !direct && moved && adopted && tried ? sample * *coefficient : sample;
}
}

__global__ void shared_lock_shared_lock_coeff_simt(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        state[0] = 0;
        state[1] = input[3] ? -1 : 0;
    }
    asc_syncthreads();
    if (lane < 2) {
        shared_lock_shared_lock_coeff_simt_detail::Readers primary{state}, spare{state + 1};
        output[lane] = shared_lock_shared_lock_coeff_simt_detail::calibrated(primary, spare, input + 2, input[lane]);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[2] = state[0];
        output[3] = state[1];
    }
}
```

### SIMD 编程：选择配置守卫的初始状态

直接构造和移动构造转交主配置。延迟获取、接管和单次尝试构造分别展示另外三种进入读阶段的方式，默认构造保留一个空守卫。一个矢量核的标量控制端先按行汇总两个输入，再取得受保护的行和校准系数。输入 [4,3,-1,2,5,0] 输出 [35,5,0,0]。输入 [4,3,-1,2,5,1] 输出 [7,1,0,-1]。

启动一个矢量核。 `state` 为两个对齐 int 的独立全局存储。状态为 -1 表示已为写者预留，非负数表示读者数。本例只读取配置，输出末两项记录所有守卫退出后的状态。

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace shared_lock_shared_lock_coeff_simd_detail {
struct Readers {
    __gm__ int* state;
    __aicore__ bool try_lock_shared() noexcept
    {
        int observed = asc_atomic_add(state, 0);
        while (observed >= 0) {
            const int prior = asc_atomic_cas(state, observed, observed + 1);
            if (prior == observed) {
                return true;
            }
            observed = prior;
        }
        return false;
    }
    __aicore__ void lock_shared() noexcept
    {
        while (!try_lock_shared()) {}
    }
    __aicore__ void unlock_shared() noexcept
    {
        asc_atomic_sub(state, 1);
    }
};

__aicore__ int calibrated(Readers& primary, Readers& spare, __gm__ const int* coefficient, int sample)
{
    using Guard = asc::std::shared_lock<Readers>;
    Guard empty;
    Guard direct(primary);
    Guard moved(asc::std::move(direct));
    Guard deferred(primary, asc::std::defer_lock);
    deferred.lock();
    primary.lock_shared();
    Guard adopted(primary, asc::std::adopt_lock);
    Guard tried(spare, asc::std::try_to_lock);
    return !empty && !direct && moved && adopted && tried ? sample * *coefficient : sample;
}
}

__global__ __vector__ void shared_lock_shared_lock_coeff_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* state)
{
    asc_atomic_exch(state, 0);
    asc_atomic_exch(state + 1, input[5] ? -1 : 0);
    shared_lock_shared_lock_coeff_simd_detail::Readers primary{state}, spare{state + 1};
    for (unsigned row = 0; row < 2; ++row) {
        const int sum = input[2 * row] + input[2 * row + 1];
        output[row] = shared_lock_shared_lock_coeff_simd_detail::calibrated(primary, spare, input + 4, sum);
    }
    output[2] = asc_atomic_add(state, 0);
    output[3] = asc_atomic_add(state + 1, 0);
}
```

## 关联API

- [本头文件的接口列表](asc_std_shared_mutex.md)
