# 头文件asc/std/cuchar

本头提供多字节字符与 char16_t、char32_t 之间的转换，支持 char8_t 的 C++20 配置还提供 char8_t 转换。设备实现使用固定的单字节 ASCII 范围。

## 使用方式

```cpp
#include <asc/std/cuchar>
```

设备端按固定 C 区域设置处理 ASCII。可从 [mbrtoc32](mbrtoc32.md) 查看缺失字节与非法输入的区别，从 [c32rtomb](c32rtomb.md) 查看逐码点转换以及分块描述符的 SIMD 写回。`char8_t` 相关的两个接口要求 C++20。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::size_t](../../language_support/asc_std_cstddef/size_t.md) | 类型别名 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::c16rtomb](c16rtomb.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::c32rtomb](c32rtomb.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::c8rtomb](c8rtomb.md) | 函数 | C++20+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::mbrtoc16](mbrtoc16.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::mbrtoc32](mbrtoc32.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::mbrtoc8](mbrtoc8.md) | 函数 | C++20+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::mbstate_t](mbstate_t.md) | 类型别名 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
