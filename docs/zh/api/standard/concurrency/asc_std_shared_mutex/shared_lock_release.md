# asc::std::shared_lock::release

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

`asc::std::shared_lock::release` 返回关联互斥对象的指针并清空自身。原先持有的共享锁仍由调用方负责解锁。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
Mutex* release() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `Mutex *` | 返回原先保存的互斥量指针，并解除锁包装器与它的关联；不执行解锁。 |

## 约束说明

可对空或关联状态调用。若原来持锁，返回后配对解锁的责任转给调用方；包装器本身为空，不再替其解锁。

## 调用示例

`out` 指向可容纳 9 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。对空包装器调用 release() 得到空指针。对持锁包装器调用后得到 ReaderState*，包装器清空，但底层仍有一个读者且没有解锁记录。调用方通过返回的指针配对解锁。 只关联的包装器也会交回原指针，此时没有待解锁的读锁。再次 release 得到空指针。预期写入 `[1, 1, 1, 1, 0, 0, 1, 0, 1]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_release(__gm__ int* out)
{
    ReaderState state;
    Guard empty;
    out[0] = empty.release() == nullptr;
    Guard owner(state);
    ReaderState* raw = owner.release();
    out[1] = raw == &state;
    out[2] = owner.mutex() == nullptr && !owner.owns_lock();
    out[3] = state.readers;
    out[4] = state.unlocks;
    raw->unlock_shared();
    out[5] = state.readers;
    ReaderState deferred_state;
    Guard deferred(deferred_state, s::defer_lock);
    out[6] = deferred.release() == &deferred_state;
    out[7] = deferred_state.unlocks;
    out[8] = deferred.release() == nullptr;
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
