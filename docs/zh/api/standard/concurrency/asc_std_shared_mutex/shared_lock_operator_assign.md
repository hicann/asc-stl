# asc::std::shared_lock::`operator=`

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

`asc::std::shared_lock::operator=` 先释放目标当前持有的共享锁，再接管源对象的互斥指针和持锁状态。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
shared_lock<Mutex>& operator=(shared_lock<Mutex>&& other) noexcept;
shared_lock& operator=(const shared_lock&) = delete;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入/输出 | 移动来源锁包装器；先释放本对象原先持有的锁，再转移互斥体关联及所有权。源对象变为空且不持锁；复制赋值被删除。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `shared_lock<Mutex> &` | 目标对象本身的引用，即 `*this`。 |

## 约束说明

当目标原先持锁时，移动赋值会先对目标原对象调用 unlock_shared。使用两个不同的包装器后，源为空，目标继承源的关联指针和所有权。

## 调用示例

### SIMT 编程：移交配置的读取份额

移动赋值释放目标的备用配置份额，再接管源的主配置份额。线程 0 和 1 分别读取同一系数，缩放各自样本。输入 [3,4,2] 输出 [6,8,0,0]。

使用一个含 32 个线程的一维线程块。 `state` 为两个对齐 int 的独立全局存储。状态为 -1 表示已为写者预留，非负数表示读者数。本例只读取配置，输出末两项记录所有守卫退出后的状态。

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

namespace shared_lock_operator_assign_coeff_simt_detail {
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
    asc::std::shared_lock<Readers> read(spare);
    asc::std::shared_lock<Readers> source(primary);
    read = asc::std::move(source);
    return !source.owns_lock() && read.mutex() == &primary ? sample * *coefficient : sample;
}
}

__global__ void shared_lock_operator_assign_coeff_simt(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        state[0] = 0;
        state[1] = 0;
    }
    asc_syncthreads();
    if (lane < 2) {
        shared_lock_operator_assign_coeff_simt_detail::Readers primary{state}, spare{state + 1};
        output[lane] = shared_lock_operator_assign_coeff_simt_detail::calibrated(primary, spare, input + 2, input[lane]);
    }
    asc_syncthreads();
    if (lane == 0) {
        output[2] = state[0];
        output[3] = state[1];
    }
}
```

### SIMD 编程：移交配置的读取份额

移动赋值释放目标的备用配置份额，再接管源的主配置份额。一个矢量核的标量控制端先按行汇总两个输入，再取得受保护的行和校准系数。输入 [4,3,-1,2,5] 输出 [35,5,0,0]。

启动一个矢量核。 `state` 为两个对齐 int 的独立全局存储。状态为 -1 表示已为写者预留，非负数表示读者数。本例只读取配置，输出末两项记录所有守卫退出后的状态。

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace shared_lock_operator_assign_coeff_simd_detail {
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
    asc::std::shared_lock<Readers> read(spare);
    asc::std::shared_lock<Readers> source(primary);
    read = asc::std::move(source);
    return !source.owns_lock() && read.mutex() == &primary ? sample * *coefficient : sample;
}
}

__global__ __vector__ void shared_lock_operator_assign_coeff_simd(__gm__ const int* input, __gm__ int* output, __gm__ int* state)
{
    asc_atomic_exch(state, 0);
    asc_atomic_exch(state + 1, 0);
    shared_lock_operator_assign_coeff_simd_detail::Readers primary{state}, spare{state + 1};
    for (unsigned row = 0; row < 2; ++row) {
        const int sum = input[2 * row] + input[2 * row + 1];
        output[row] = shared_lock_operator_assign_coeff_simd_detail::calibrated(primary, spare, input + 4, sum);
    }
    output[2] = asc_atomic_add(state, 0);
    output[3] = asc_atomic_add(state + 1, 0);
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
