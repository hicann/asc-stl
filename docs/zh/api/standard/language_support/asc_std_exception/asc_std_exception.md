# 头文件asc/std/exception

该头文件公开无参数终止函数 `asc::std::terminate()`。它不会返回，因此只能在处理无法继续执行的错误时调用。

## 使用方式

```cpp
#include <asc/std/exception>
```

见 [terminate 的 Kernel 示例](terminate.md)，其中列出就绪标志为零和非零时各自的执行结果。

在解引用分块数据前验证描述符。合法空块继续执行并写出零；越界描述符触发当前执行位置的终止路径。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::terminate](terminate.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
