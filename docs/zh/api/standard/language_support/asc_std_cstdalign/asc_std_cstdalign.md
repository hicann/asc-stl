# 头文件asc/std/cstdalign

`__alignas_is_defined` 是 C++17 的兼容宏。`alignas(16)` 可以给类型指定 16 字节对齐，`alignof(T)` 可以读取类型 `T` 的对齐字节数。这些语言特性在 C++17 和 C++20 下均可直接使用。

## 使用方式

```cpp
#include <asc/std/cstdalign>
```

C++17 下，如果此前没有定义 `__alignas_is_defined`，本头文件将其定义为 1。C++20 下可继续包含此头文件，并保留宏原先的定义状态。两种模式的输出见 [__alignas_is_defined](alignas_is_defined.md)。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [__alignas_is_defined](alignas_is_defined.md) | 宏 | 仅C++17 | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
