# asc::std::shared_lock::unlock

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

`asc::std::shared_lock::unlock` 调用底层对象的 `unlock_shared()` 释放当前共享锁，仍保留与该互斥对象的关联。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
void unlock();
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

调用前须持有这个对象的共享锁。成功返回后仍关联原对象，可以重新申请；再次解锁前必须先取得所有权。

## 调用示例

`out` 指向可容纳 5 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。只有持锁时才调用 unlock()。普通构造先取得一个读锁，显式解锁后所有权清除、读者数变为 0，但包装器仍关联原对象。析构时不会再次解锁。预期写入 `[1, 0, 1, 0, 1]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_unlock(__gm__ int* out)
{
    ReaderState state;
    Guard guard(state);
    out[0] = guard.owns_lock();
    guard.unlock();
    out[1] = guard.owns_lock();
    out[2] = guard.mutex() == &state;
    out[3] = state.readers;
    out[4] = state.unlocks;
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
