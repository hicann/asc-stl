# asc::std::shared_lock::swap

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

`asc::std::shared_lock::swap` 交换两个对象的互斥指针和持锁状态。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
void swap(shared_lock<Mutex>& other) noexcept;
```

自由函数接受底层 Mutex 类型相同的两个可修改包装器，调用成员 swap 交换它们。

```cpp
namespace asc::std {
template<class Mutex>
void swap(shared_lock<Mutex>& left, shared_lock<Mutex>& right) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入/输出 | 成员函数的参数，类型为 `shared_lock&`；与当前对象交换状态。 |
| `left`, `right` | 输入/输出 | 自由函数的两个 `shared_lock<Mutex>&` 参数；交换后各自持有对方原有的指针和持锁状态。 |

## 返回值说明

无返回值。

## 约束说明

交换前底层对象都须在使用期间保持有效。交换后关联指针与所有权成对转移，成员和非成员形式均不会调用底层加锁或解锁操作。

## 调用示例

`out` 指向可容纳 6 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。成员 swap 接收另一个 Guard&；非成员 swap 接收两个 Guard&。第一次交换关联对象和所有权，第二次恢复初始状态。整个过程中底层对象 a 始终只有一个读者，没有发生额外解锁。预期写入 `[1, 1, 1, 1, 1, 0]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_swap(__gm__ int* out)
{
    ReaderState a, b;
    Guard left(a);
    Guard right(b, s::defer_lock);
    left.swap(right);
    out[0] = left.mutex() == &b && !left.owns_lock();
    out[1] = right.mutex() == &a && right.owns_lock();
    s::swap(left, right);
    out[2] = left.mutex() == &a && left.owns_lock();
    out[3] = right.mutex() == &b && !right.owns_lock();
    out[4] = a.readers;
    out[5] = a.unlocks;
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
