# 头文件asc/std/cerrno

提供C兼容的errno错误码宏

## 使用方式

```cpp
#include <asc/std/cerrno>
```

`errno` 仅在 Host 端可读写。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [EDOM](edom.md) | 宏 | C++17+ | Host（完整接口）、Device（常量接口） | Ascend 950 |
| [EILSEQ](eilseq.md) | 宏 | C++17+ | Host（完整接口）、Device（常量接口） | Ascend 950 |
| [ERANGE](erange.md) | 宏 | C++17+ | Host（完整接口）、Device（常量接口） | Ascend 950 |
| [errno](errno.md) | 宏 | C++17+ | 仅 Host，可读写的 errno 状态 | Ascend 950 |
