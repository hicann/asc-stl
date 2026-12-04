# asc::std::shared_lock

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

`asc::std::shared_lock` 管理调用方提供的互斥对象的一份共享锁。持锁的对象离开作用域时会自动解锁。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 声明

```cpp
namespace asc::std {
template<class Mutex> class shared_lock;
} // namespace asc::std
```

## 约束说明

包装器管理调用方对象的一份共享所有权。默认状态为空，单独的关联指针不代表已经持锁。只有仍拥有锁的包装器才在析构时解锁。 Host、AI Core SIMD 和 SIMT 可使用包装器；Kernel 中实际调用的 Mutex 成员必须支持当前设备模式，且设备路径不能抛异常。

包装器保存指向 Mutex 的指针和一个所有权标记。接受单个 Mutex& 的构造函数及 lock() 调用 lock_shared()。带 try_to_lock 的构造函数及 try_lock() 调用 try_lock_shared()，以返回的布尔值记录是否成功。unlock() 和持锁包装器的析构函数会调用 unlock_shared()。跨线程互斥由底层对象实现。调用获取操作前需建立关联，调用解锁操作前需先取得所有权。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。defer_lock 让 guard 先关联 state。调用 lock 后只有一个读者；guard 离开作用域时调用 unlock_shared 一次，使读者数归零。预期写入 `[0, 1, 0, 1]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock(__gm__ int* out)
{
    ReaderState state;
    {
        Guard guard(state, s::defer_lock);
        out[0] = guard.owns_lock();
        guard.lock();
        out[1] = state.readers;
    }
    out[2] = state.readers;
    out[3] = state.unlocks;
}
```

## 关联API

- [本头文件的接口列表](asc_std_shared_mutex.md)
