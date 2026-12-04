# 头文件asc/std/cerrno

提供C兼容的errno错误码宏

## 使用方式

```cpp
#include <asc/std/cerrno>
```

Host 可读写平台的 [errno](errno.md)。在设备端，需要报告错误的 Kernel 可将 [EDOM](edom.md)、[EILSEQ](eilseq.md) 或 [ERANGE](erange.md) 显式写入调用方的状态槽。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [EDOM](edom.md) | 宏 | C++17+ | Host（完整接口）、Device（常量接口） | Ascend 950 |
| [EILSEQ](eilseq.md) | 宏 | C++17+ | Host（完整接口）、Device（常量接口） | Ascend 950 |
| [ERANGE](erange.md) | 宏 | C++17+ | Host（完整接口）、Device（常量接口） | Ascend 950 |
| [errno](errno.md) | 宏 | C++17+ | 仅 Host，可读写的 errno 状态 | Ascend 950 |
