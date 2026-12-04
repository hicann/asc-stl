# 头文件asc/std/cassert

提供断言宏，用于检查运行期条件

## 使用方式

```cpp
#include <asc/std/cassert>
```

[断言示例](assert.md) 用计数器说明 `NDEBUG` 如何控制条件是否求值。启用断言时，失败的条件会中止当前 Kernel 的正常执行。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [assert](assert.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
