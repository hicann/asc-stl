# asc::std::shared_lock::mutex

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

`asc::std::shared_lock::mutex` 返回指向关联互斥对象的指针；没有关联对象时返回 `nullptr`。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
Mutex* mutex() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `Mutex *` | 关联的互斥对象指针；空对象返回 `nullptr`。 |

## 约束说明

可在空、仅关联和持锁状态查询。返回的指针不会延长底层对象的生命周期，也不改变所有权。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。mutex() 不接收参数，返回 ReaderState*。空包装器返回空指针。另一个包装器在等待加锁、持锁与解锁后三种状态均关联同一个 state。预期写入 `[1, 1, 1, 1]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_mutex(__gm__ int* out)
{
    ReaderState state;
    Guard empty;
    Guard associated(state, s::defer_lock);
    out[0] = empty.mutex() == nullptr;
    out[1] = associated.mutex() == &state;
    associated.lock();
    out[2] = associated.mutex() == &state;
    associated.unlock();
    out[3] = associated.mutex() == &state;
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
