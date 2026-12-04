# 头文件asc/std/latch

提供一次性倒计数同步功能；计数递减至零后，等待的线程可以继续执行

## 使用方式

```cpp
#include <asc/std/latch>
```

一次倒计数只使用一次。参见 [latch](latch.md) 的单线程 SIMT Kernel。初值为 2 时，第一次到达后 try_wait() 返回 false，最后一次到达后返回 true。多线程共享时，先在全局内存中构造一个对象，再让参与线程访问它。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::latch](latch.md) | 类 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::latch::arrive_and_wait](latch_arrive_and_wait.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::latch::count_down](latch_count_down.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::latch::latch](latch_latch.md) | 构造函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::latch::max](latch_max.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::latch::try_wait](latch_try_wait.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::latch::wait](latch_wait.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
