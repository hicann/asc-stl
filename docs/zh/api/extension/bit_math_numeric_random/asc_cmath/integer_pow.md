# asc::integer_pow

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

此标量函数用平方求幂计算整数幂。UB 中的浮点幂见 [pow](pow.md)。

头文件路径为：`<asc/cmath>`。

精确计算整数底数的非负整数次幂，返回底数类型 T。

## 函数原型

```cpp
namespace asc {
template<class T, class E>
[[nodiscard]] constexpr T integer_pow(T base, E exponent) noexcept;
}
```

## 参数说明

`base` 是 `T` 类型的整数底数。`exponent` 是 `E` 类型的非负整数指数。两个类型独立推导，例如 `integer_pow(-2, 7u)` 返回 `int` 类型的 −128。

## 返回值说明

`T` — 精确计算整数底数的非负整数次幂，返回底数类型 T。

## 约束说明

指数 E 非负，最终数学结果可由 T 表示。指数为0时返回1，包括0^0；底数0的正次幂为0；1恒为1，-1按奇偶返回±1。负指数和越界违例，不按无符号回绕定义结果。最终无用平方不会使合法结果失败。

整数模板仅支持不超过64位的 signed char、short、int、long、long long 及五种对应无符号类型；别名按实际类型判定。bool、普通char、其他字符、枚举、浮点和低精度包装不参与重载。

调用者须满足数值先决条件。违反条件的调用无法作为常量表达式。运行时可定义 `asc_stl_lib_enable_assertions` 启用诊断并在失败时终止，默认配置下违反条件的行为未定义。支持C++17/20的constexpr、noexcept；返回T不随整数提升变化。适用于Host、950PR/950DT的SIMT及普通SIMD标量控制代码。

## 调用示例

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::integer_pow(-2, 7u) == -128 && asc::integer_pow(0, 0) == 1;
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
