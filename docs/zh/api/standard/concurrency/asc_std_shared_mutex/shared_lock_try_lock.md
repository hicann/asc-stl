# asc::std::shared_lock::try_lock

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

`asc::std::shared_lock::try_lock` 尝试获取关联互斥对象的共享锁。取得锁时返回 `true`，暂时无法取得时返回 `false`。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
bool try_lock();
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 本次成功取得共享锁时返回 `true`；未取得时返回 `false`。 |

## 约束说明

调用前须关联有效的底层对象且尚未持锁。返回 true 时获得共享所有权；返回 false 时仅保留关联，之后可以重试。

## 调用示例

`out` 指向可容纳 5 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。try_lock() 需要已关联且未持锁的包装器，只尝试一次。底层拒绝第一次尝试后仍可重试；第二次允许获取，返回 true 并记录所有权。此后先解锁，避免在持锁时重复申请。预期写入 `[0, 0, 1, 1, 1]`。

```cpp
#include <asc/std/shared_mutex>

namespace s = asc::std;

struct ReaderState {
    int readers = 0;
    int unlocks = 0;
    bool available = true;
    CANN_ASC_STL_API void lock_shared() noexcept { ++readers; }
    CANN_ASC_STL_API bool try_lock_shared() noexcept
    {
        if (!available) return false;
        ++readers;
        return true;
    }
    CANN_ASC_STL_API void unlock_shared() noexcept
    {
        --readers;
        ++unlocks;
    }
};
using Guard = s::shared_lock<ReaderState>;

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_try_lock(__gm__ int* out)
{
    ReaderState state;
    Guard guard(state, s::defer_lock);
    state.available = false;
    out[0] = guard.try_lock();
    out[1] = guard.owns_lock();
    state.available = true;
    out[2] = guard.try_lock();
    out[3] = guard.owns_lock();
    out[4] = state.readers;
    guard.unlock();
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
