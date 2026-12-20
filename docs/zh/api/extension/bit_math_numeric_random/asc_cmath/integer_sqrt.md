# asc::integer_sqrt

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

头文件路径为：`<asc/cmath>`。

精确返回非负整数平方根向下取整的 T 值 r，满足无界数学关系 r² <= value < (r+1)²。

## 函数原型

```cpp
namespace asc {
template<class T>
[[nodiscard]] constexpr T integer_sqrt(T value) noexcept;
}
```

## 参数说明

参数名与类型顺序见上述原型。T 为输入及返回的整数类型；E 仅表示指数类型，不与底数做通常算术转换。

## 返回值说明

`T` — 精确返回非负整数平方根向下取整的 T 值 r，满足无界数学关系 r² <= value < (r+1)²。

## 约束说明

输入非负。0和1返回自身；类型最大值也有精确整数结果。定义中的平方不要求由 T 存储；实现不依赖浮点平方根后截断。

整数模板仅支持不超过64位的 signed char、short、int、long、long long 及五种对应无符号类型；别名按实际类型判定。bool、普通char、其他字符、枚举、浮点和低精度包装不参与重载。二元参数同T，混合类型先由调用方确认值可表示再统一转换。

调用者须满足数值先决条件。违反条件的调用无法作为常量表达式。运行时可定义 `ASC_ENABLE_ASSERTIONS` 启用诊断并在失败时终止，默认配置下违反条件的行为未定义。支持C++17/20的constexpr、noexcept；返回T不随整数提升变化。适用于Host、950PR/950DT的SIMT及普通SIMD标量控制代码。

## 调用示例

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::integer_sqrt(~0ULL) == 4294967295ULL && asc::integer_sqrt(80u) == 8u;
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
