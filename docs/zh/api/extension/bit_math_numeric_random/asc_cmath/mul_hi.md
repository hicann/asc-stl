# asc::mul_hi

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

本页约束适用于主线的无符号重载。实验入口另外提供[有符号乘积高位](mul_hi_signed.md)。

头文件路径为：`<asc/cmath>`。

令 W 为 T 的无符号值位数，返回完整数学乘积 floor(left*right/2^W)，即乘积的高 W 位。

## 函数原型

```cpp
namespace asc {
template<class T>
[[nodiscard]] constexpr T mul_hi(T left, T right) noexcept;
}
```

## 参数说明

left 和 right 为相同无符号类型的乘数。

## 返回值说明

`T` — 令 W 为 T 的无符号值位数，返回完整数学乘积 floor(left*right/2^W)，即乘积的高 W 位。

## 约束说明

T 限五种受支持的标准无符号整数，两个操作数同类型。完整乘积可占2W位，无须放入 T；无需 Device 128位整数。窄整数按原类型的 W 定义高半部分。

整数模板仅支持不超过64位的 signed char、short、int、long、long long 及五种对应无符号类型；别名按实际类型判定。bool、普通char、其他字符、枚举、浮点和低精度包装不参与重载。

调用者须满足数值先决条件。违反条件的调用无法作为常量表达式。运行时可定义 `asc_stl_lib_enable_assertions` 启用诊断并在失败时终止，默认配置下违反条件的行为未定义。支持C++17/20的constexpr、noexcept；返回T不随整数提升变化。适用于Host、950PR/950DT的SIMT及普通SIMD标量控制代码。

## 调用示例

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::mul_hi(~0ULL, ~0ULL) == ~0ULL - 1;
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
