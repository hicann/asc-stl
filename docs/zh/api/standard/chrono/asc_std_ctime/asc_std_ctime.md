# 头文件asc/std/ctime

提供C兼容日期时间类型和函数

## 使用方式

```cpp
#include <asc/std/ctime>
```

[clock](clock.md) 在单个设备线程内采样 tick，[difftime](difftime.md) 对给定的两个秒值求差。需记录日历时间时，在 Host 调用 [timespec_get](timespec_get.md)。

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
