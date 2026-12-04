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

`out` 指向可容纳 11 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。源和目标是两个不同的包装器，分别持有不同对象的共享锁。移动赋值先释放目标原有的锁，再接管源的指针和所有权。源变为空，返回值引用目标，新的锁在目标析构时释放。复制赋值已删除。 从只关联的包装器移动赋值会保留关联，读者数仍为零。当前实现中，持锁包装器对自身移动赋值会解锁一次并变为空状态。预期写入 `[1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_operator_assign(__gm__ int* out)
{
    ReaderState original, replacement;
    {
        Guard target(original);
        Guard source(replacement);
        Guard& result = (target = static_cast<Guard&&>(source));
        out[0] = &result == &target;
        out[1] = original.unlocks;
        out[2] = target.mutex() == &replacement && target.owns_lock();
        out[3] = source.mutex() == nullptr && !source.owns_lock();
    }
    out[4] = replacement.unlocks;
    out[5] = s::is_copy_assignable_v<Guard>;
    ReaderState deferred_state;
    Guard deferred(deferred_state, s::defer_lock), target;
    target = static_cast<Guard&&>(deferred);
    out[6] = target.mutex() == &deferred_state && !target.owns_lock();
    out[7] = deferred.mutex() == nullptr;
    out[8] = deferred_state.readers;
    target.lock();
    Guard& same = target;
    target = static_cast<Guard&&>(same);
    out[9] = deferred_state.unlocks;
    out[10] = target.mutex() != nullptr || target.owns_lock();
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
