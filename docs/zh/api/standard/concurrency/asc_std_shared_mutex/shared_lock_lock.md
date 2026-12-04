# asc::std::shared_lock::lock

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

`asc::std::shared_lock::lock` 对关联的互斥对象调用 `lock_shared()`，取得共享锁后返回。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
void lock();
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

调用前须关联有效的底层对象且尚未持有共享锁。若底层 lock_shared 会阻塞，参与的执行单元必须能让持锁者继续运行并释放锁。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。lock() 无参数。调用前 guard 已关联有效对象且未持有锁，底层读锁可以立即获得。调用后拥有锁并增加一个读者，最后显式解锁。预期写入 `[1, 0, 1, 1]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_lock(__gm__ int* out)
{
    ReaderState state;
    Guard guard(state, s::defer_lock);
    out[0] = guard.mutex() == &state;
    out[1] = guard.owns_lock();
    guard.lock();
    out[2] = guard.owns_lock();
    out[3] = state.readers;
    guard.unlock();
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
