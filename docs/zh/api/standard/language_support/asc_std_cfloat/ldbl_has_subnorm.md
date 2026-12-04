# LDBL_HAS_SUBNORM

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

头文件为 `<asc/std/cfloat>`。

`LDBL_HAS_SUBNORM` 指示 `long double` 是否支持次正规数，即介于零与最小正正规值之间的正数及其相反数。1 表示支持，0 表示不支持，−1 表示无法确定。设备指令对次正规输入的处理还取决于该指令的算术规则。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_HAS_SUBNORM`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。第一个输出是 long double 的次正规支持标志，第二个输出检查它与 `numeric_limits<long double>::has_denorm` 是否相等。950PR 上预期依次写入 `[1, 1]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_ldbl_has_subnorm(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<long double>;
    out[0] = LDBL_HAS_SUBNORM;
    out[1] = LDBL_HAS_SUBNORM == static_cast<int>(limits::has_denorm);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
