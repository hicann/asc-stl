# 头文件asc/std/cfloat

提供浮点类型精度、范围和表示特征宏

## 使用方式

```cpp
#include <asc/std/cfloat>
```

Kernel 示例见 [flt_eval_method](flt_eval_method.md)。该整数描述浮点表达式的中间计算精度。0 表示按表达式类型求值，1 表示 float 和 double 至少用 double，2 表示使用 long double，−1 表示无法确定。输出是设备编译器选择的模式。

本头文件从平台的 `<float.h>` 引入 C++17/20 规定的 40 个浮点特征宏。`FLT_`、`DBL_`、`LDBL_` 三组分别描述 float、double 和 long double。设备示例读取格式参数，或在编译时比较浮点常量后写回整数。实际浮点运算的可用性取决于目标指令和数据类型。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [DBL_DECIMAL_DIG](dbl_decimal_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_DIG](dbl_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_EPSILON](dbl_epsilon.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_HAS_SUBNORM](dbl_has_subnorm.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MANT_DIG](dbl_mant_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MAX](dbl_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MAX_10_EXP](dbl_max_10_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MAX_EXP](dbl_max_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MIN](dbl_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MIN_10_EXP](dbl_min_10_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_MIN_EXP](dbl_min_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DBL_TRUE_MIN](dbl_true_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [DECIMAL_DIG](decimal_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_DECIMAL_DIG](flt_decimal_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_DIG](flt_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_EPSILON](flt_epsilon.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_EVAL_METHOD](flt_eval_method.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_HAS_SUBNORM](flt_has_subnorm.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MANT_DIG](flt_mant_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MAX](flt_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MAX_10_EXP](flt_max_10_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MAX_EXP](flt_max_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MIN](flt_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MIN_10_EXP](flt_min_10_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_MIN_EXP](flt_min_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_RADIX](flt_radix.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_ROUNDS](flt_rounds.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [FLT_TRUE_MIN](flt_true_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_DECIMAL_DIG](ldbl_decimal_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_DIG](ldbl_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_EPSILON](ldbl_epsilon.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_HAS_SUBNORM](ldbl_has_subnorm.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MANT_DIG](ldbl_mant_dig.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MAX](ldbl_max.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MAX_10_EXP](ldbl_max_10_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MAX_EXP](ldbl_max_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MIN](ldbl_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MIN_10_EXP](ldbl_min_10_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_MIN_EXP](ldbl_min_exp.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [LDBL_TRUE_MIN](ldbl_true_min.md) | 宏 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
