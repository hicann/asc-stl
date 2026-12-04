# asc::std::shared_lock::shared_lock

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

`asc::std::shared_lock::shared_lock` 可以创建空的锁管理对象，也可以关联互斥对象并选择立即加锁、延迟加锁、尝试加锁或接管已有共享锁。移动构造会接管源对象的状态。

标准语义参考：[cppreference `shared_mutex`](https://en.cppreference.com/w/cpp/header/shared_mutex)。

## 函数原型

### 原型1

```cpp
explicit shared_lock(Mutex& mutex);
```

### 原型2

```cpp
shared_lock(Mutex& mutex, adopt_lock_t tag) noexcept;
```

### 原型3

```cpp
shared_lock(Mutex& mutex, defer_lock_t tag) noexcept;
```

### 原型4

```cpp
shared_lock(Mutex& mutex, try_to_lock_t tag);
```

### 原型5

```cpp
shared_lock(shared_lock<Mutex>&& other) noexcept;
```

### 原型6

```cpp
shared_lock() noexcept = default;
```

该类禁止拷贝构造。

```cpp
shared_lock(const shared_lock&) = delete;
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被关联的共享互斥体对象；构造时对其加共享锁，锁所有权由本对象持有。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 当前线程已持有共享锁的共享互斥体对象；构造后由本对象接管该锁所有权。 |
| `tag` | 输入 | adopt_lock_t标记，写作asc::std::adopt_lock；表示接管调用线程已持有的共享锁。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 被关联但不在构造时加锁的共享互斥体对象；构造后尚未持有锁。 |
| `tag` | 输入 | defer_lock_t标记，写作asc::std::defer_lock；表示暂不加锁。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `mutex` | 输入/输出 | 尝试加共享锁的共享互斥体对象；构造时以try_lock_shared非阻塞地尝试取得锁。 |
| `tag` | 输入 | try_to_lock_t标记，写作asc::std::try_to_lock；表示尝试加锁而不阻塞。 |

### 原型5的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入/输出 | 被移动构造的另一shared_lock对象；移动后其不再关联互斥体、不持有锁。 |

### 原型6的参数

无参数。

## 返回值说明

无返回值。

## 约束说明

直接构造可等待可用的共享锁，defer_lock 仅关联对象，try_to_lock 只尝试一次。adopt_lock 需要调用线程已持有共享锁且可将管理职责交给本包装器。移动构造后源为空。 Host、AI Core SIMD 和 SIMT 可使用包装器；Kernel 中实际调用的 Mutex 成员必须支持当前设备模式，且设备路径不能抛异常。

## 调用示例

`out` 指向可容纳 11 个 `int` 的全局内存。ReaderState 是单线程示例类型，用计数记录加锁和解锁。涵盖全部六个可调用构造形式。默认构造为空；传 ReaderState& 立即加锁；defer_lock 只关联；try_to_lock 尝试一次，这里预设失败；adopt_lock 接管调用方已经取得的锁，没有再次加锁；传入右值包装器则转移所有权。复制构造已删除。所有 ReaderState 均比包装器活得更久。 第二次使用 try_to_lock 构造时底层状态可用，因此成功持有一份读锁，离开作用域后读者数归零。预期写入 `[1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0]`。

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

extern "C" __global__ __vector__ void example_shared_mutex_shared_lock_shared_lock(__gm__ int* out)
{
    ReaderState direct_state, deferred_state, tried_state, adopted_state;
    Guard empty;
    out[0] = empty.mutex() == nullptr && !empty.owns_lock();
    Guard direct(direct_state);
    out[1] = direct_state.readers;
    Guard deferred(deferred_state, s::defer_lock);
    out[2] = deferred.mutex() == &deferred_state && !deferred.owns_lock();
    tried_state.available = false;
    Guard tried(tried_state, s::try_to_lock);
    out[3] = tried.owns_lock();
    adopted_state.lock_shared();
    Guard adopted(adopted_state, s::adopt_lock);
    out[4] = adopted.owns_lock() && adopted_state.readers == 1;
    Guard moved(static_cast<Guard&&>(direct));
    out[5] = moved.mutex() == &direct_state && moved.owns_lock();
    out[6] = direct.mutex() == nullptr && !direct.owns_lock();
    out[7] = s::is_copy_constructible_v<Guard>;
    ReaderState ready;
    {
        Guard success(ready, s::try_to_lock);
        out[8] = success.owns_lock() && success.mutex() == &ready;
        out[9] = ready.readers;
    }
    out[10] = ready.readers;
}
```

## 关联API

- [本头文件的接口列表](asc_std_shared_mutex.md)
