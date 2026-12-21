# 头文件asc/std/shared_mutex

提供 `shared_lock<Mutex>` 及其 `swap` 操作，用于管理调用方提供的共享锁对象。多个读者能否同时进入、如何与写者互斥，由底层 Mutex 的实现决定。

## 使用方式

```cpp
#include <asc/std/shared_mutex>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::swap](shared_lock_swap.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock](shared_lock.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::lock](shared_lock_lock.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::mutex](shared_lock_mutex.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::mutex_type](shared_lock_mutex_type.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::`operator=`](shared_lock_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::owns_lock](shared_lock_owns_lock.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::operator bool](shared_lock_owns_lock.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::release](shared_lock_release.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::shared_lock](shared_lock_shared_lock.md) | 构造函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::swap](shared_lock_swap.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::try_lock](shared_lock_try_lock.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::unlock](shared_lock_unlock.md) | 成员函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::shared_lock::~shared_lock](shared_lock_destructor_shared_lock.md) | 析构函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
