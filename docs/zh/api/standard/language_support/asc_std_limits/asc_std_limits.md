# 头文件asc/std/limits

提供数值类型的最小值、最大值、精度和表示属性

## 使用方式

```cpp
#include <asc/std/limits>
```

[numeric_limits](numeric_limits.md) 的成员表列出各项数值特征，示例用类型的边界值初始化最大池化结果并将像素值转换为字节。另见[权重存储中的次正规数](float_denorm_style.md)和[舍入误差检查](float_round_style.md)。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::float_denorm_style](float_denorm_style.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::float_round_style](float_round_style.md) | 枚举 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::numeric_limits](numeric_limits.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
