# asc::std::shared_lock::owns_lock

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

`asc::std::shared_lock::owns_lock` 报告此对象是否持有共享锁。显式转换为 `bool` 得到相同结果。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

所属类型：[`asc::std::shared_lock`](shared_lock.md)。

```cpp
bool owns_lock() const noexcept;
explicit operator bool() const noexcept;
```

显式布尔转换可用于条件判断或 static_cast<bool>。用包装器直接拷贝初始化一个 bool 不会触发这个转换。

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 包装器持有共享锁时返回 `true`；空或只关联时返回 `false`。 |

## 约束说明

可对任意有效包装器查询，包括已移动的源对象。显式转为 bool 与 owns_lock() 一致。仅关联互斥对象时结果为 false。

## 调用示例

`out` 指向可容纳 7 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。owns_lock() 和显式转 bool 都检查共享锁所有权。空状态和只关联状态都为假，成功加锁后两种观察都为真，解锁后为假。 最后两项检查 const 包装器可显式转 bool，但不会隐式转 bool。预期写入 `[0, 0, 1, 1, 0, 1, 0]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_owns_lock(__gm__ int* out)
{
    ReaderState state;
    Guard empty;
    Guard guard(state, s::defer_lock);
    out[0] = empty.owns_lock();
    out[1] = static_cast<bool>(guard);
    guard.lock();
    out[2] = guard.owns_lock();
    out[3] = static_cast<bool>(guard);
    guard.unlock();
    out[4] = guard.owns_lock();
    out[5] = s::is_constructible_v<bool, const Guard&>;
    out[6] = s::is_convertible_v<const Guard&, bool>;
}
```

## 关联API

- [`asc::std::shared_lock`](shared_lock.md)
- [本头文件的接口列表](asc_std_shared_mutex.md)
