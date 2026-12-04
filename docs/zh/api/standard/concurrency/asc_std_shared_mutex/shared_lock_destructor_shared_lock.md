# asc::std::shared_lock::~shared_lock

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

`asc::std::shared_lock::~shared_lock` 在对象仍持锁时调用底层互斥对象的 `unlock_shared()`。空对象或仅关联互斥对象时不执行解锁。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

```cpp
~shared_lock();
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

若包装器仍持锁，底层对象必须在析构期间保持有效。此时析构调用一次 unlock_shared；若为空或只关联对象，则不调用。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。空包装器和延迟加锁的包装器均未持锁，析构时解锁次数仍为 0。以普通构造获得所有权后，析构会解锁一次。底层对象在两个作用域结束后仍然有效。预期写入 `[0, 1, 0, 1]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_destructor_shared_lock(__gm__ int* out)
{
    ReaderState state;
    {
        Guard empty;
        Guard deferred(state, s::defer_lock);
    }
    out[0] = state.unlocks;
    {
        Guard owner(state);
        out[1] = state.readers;
    }
    out[2] = state.readers;
    out[3] = state.unlocks;
}
```

## 关联API

- [本头文件的接口列表](asc_std_shared_mutex.md)
