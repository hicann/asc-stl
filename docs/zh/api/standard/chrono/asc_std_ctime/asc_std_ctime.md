# 头文件asc/std/ctime

提供C兼容日期时间类型和函数

## 使用方式

```cpp
#include <asc/std/ctime>
```

Kernel 可用 [clock](clock.md) 读取本地 tick，或用 [difftime](difftime.md) 计算两个给定秒值的差。查询当前日历时间需由 Host 调用 [time](time.md) 或 [timespec_get](timespec_get.md)。

Host 从系统 <time.h> 导入 clock_t、time_t、size_t 和 timespec。设备独立声明这些类型。timespec 中的 tv_sec 存整秒，tv_nsec 存剩余纳秒。TIME_UTC 和 CLOCKS_PER_SEC 是全局宏。设备可以操作给定的时间值；只有 Host 提供本头声明的 time 和 timespec_get 两个日历时间查询。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [CLOCKS_PER_SEC](clocks_per_sec.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::clock](clock.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::clock_t](clock_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::difftime](difftime.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::time](time.md) | 函数 | `C++17+` | Host | Ascend 950 |
| [asc::std::time_t](time_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::timespec](timespec.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::timespec_get](timespec_get.md) | 函数 | `C++17+` | Host | Ascend 950 |
| [TIME_UTC](time_utc.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::size_t](size_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::timespec::tv_sec](timespec.md) | 数据成员 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::timespec::tv_nsec](timespec.md) | 数据成员 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
