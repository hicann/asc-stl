# 头文件asc/std/barrier

提供可重复使用的同步屏障，使多个线程到达同一同步点后再继续执行

## 使用方式

```cpp
#include <asc/std/barrier>
```

[barrier](barrier.md) 在两个线程完成部分和后调用完成函数。[arrive](barrier_arrive.md) 按逻辑分片数累计到达，[arrive_and_drop](barrier_arrive_and_drop.md) 处理某一路输入提前结束的情况。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::barrier](barrier.md) | 类模板 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::arrival_token](barrier_arrival_token.md) | 类 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::arrive](barrier_arrive.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::arrive_and_drop](barrier_arrive_and_drop.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::arrive_and_wait](barrier_arrive_and_wait.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::barrier](barrier_barrier.md) | 构造函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::max](barrier_max.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::wait](barrier_wait.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::barrier::operator=](barrier_operator_assign.md) | 已删除的成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
