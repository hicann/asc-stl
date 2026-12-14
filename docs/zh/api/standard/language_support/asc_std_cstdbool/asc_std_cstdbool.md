# 头文件asc/std/cstdbool

`__bool_true_false_are_defined` 是 C++17 的兼容宏。`bool` 是布尔类型。它的两个值是 `true` 和 `false`，转换为 `int` 后分别为 1 和 0。这些语言特性在 C++17 和 C++20 下均可直接使用。

## 使用方式

```cpp
#include <asc/std/cstdbool>
```

[任务使能示例](bool_true_false_are_defined.md)将 C 配置字段转换为逐任务掩码，并处理兼容宏在不同标准下的可见性。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [__bool_true_false_are_defined](bool_true_false_are_defined.md) | 宏 | 仅C++17 | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
