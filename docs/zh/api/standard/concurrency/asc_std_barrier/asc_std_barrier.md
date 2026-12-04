# 头文件asc/std/barrier

提供可重复使用的同步屏障，使多个线程到达同一同步点后再继续执行

## 使用方式

```cpp
#include <asc/std/barrier>
```

Kernel 调用与输出见 [barrier](barrier.md)。storage 是与 out 分开的、可容纳 256 字节且满足 gate 对齐要求的 GM。回调将偏移 128 字节处的计数加一。expected=2 表示每个阶段需登记两次到达。第一次 arrive 后尚缺一次，回调次数仍是 0；arrive_and_wait 补足并完成第一阶段。第二阶段由一次 arrive(2) 登记两份。两个令牌都在对应阶段刚完成时等待。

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
