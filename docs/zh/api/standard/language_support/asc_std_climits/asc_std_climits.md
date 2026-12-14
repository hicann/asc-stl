# 头文件asc/std/climits

提供基础整数类型的取值范围宏

## 使用方式

```cpp
#include <asc/std/climits>
```

[UINT_MAX](uint_max.md) 用无符号最大值标记组内缺失的匹配。[UCHAR_MAX](uchar_max.md) 分别演示向量核对整块透明度求反，以及 SIMT 线程对单个像素的曝光结果限幅。[MB_LEN_MAX](mb_len_max.md) 检查编码字符是否能放入一个固定容量槽位。

本头文件从平台的 `<limits.h>` 引入 C++17/20 规定的 19 个整数及字符界限宏。其中 `MB_LEN_MAX` 的单位是字节，其他条目描述整数类型的位数或取值边界。平台扩展宏随目标工具链变化。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [CHAR_BIT](char_bit.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CHAR_MAX](char_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [CHAR_MIN](char_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_MAX](int_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [INT_MIN](int_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LLONG_MAX](llong_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LLONG_MIN](llong_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LONG_MAX](long_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LONG_MIN](long_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [MB_LEN_MAX](mb_len_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SCHAR_MAX](schar_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SCHAR_MIN](schar_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SHRT_MAX](shrt_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [SHRT_MIN](shrt_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UCHAR_MAX](uchar_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [UINT_MAX](uint_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [ULLONG_MAX](ullong_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [ULONG_MAX](ulong_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [USHRT_MAX](ushrt_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
