# asc::std::shared_lock::mutex_type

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

`asc::std::shared_lock::mutex_type` 是模板实参 `Mutex` 的类型别名。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 声明

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
using mutex_type = Mutex;
```

## 约束说明

类型别名保留模板实参 Mutex。通过该类型构造的对象须实现示例中使用的共享加锁操作，并在包装器使用它时保持有效。

## 调用示例

`out` 指向可容纳 3 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。shared_lock<ReaderState>::mutex_type 就是模板参数 ReaderState。以 M 构造底层对象，mutex() 的返回类型是 M*，并且返回该对象地址。预期写入 `[1, 1, 1]`。

```cpp
#include <asc/std/shared_mutex>
#include <asc/std/type_traits>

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_mutex_type(__gm__ int* out)
{
    using M = Guard::mutex_type;
    M state;
    Guard guard(state, s::defer_lock);
    out[0] = s::is_same_v<M, ReaderState>;
    out[1] = s::is_same_v<decltype(guard.mutex()), M*>;
    out[2] = guard.mutex() == &state;
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
