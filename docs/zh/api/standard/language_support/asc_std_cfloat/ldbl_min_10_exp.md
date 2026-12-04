# LDBL_MIN_10_EXP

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

`LDBL_MIN_10_EXP` 给出使 10 的 e 次幂处于 `long double` 正规数范围的最小整数 e。它按十进制描述接近零一侧的指数边界。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_MIN_10_EXP`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。第一个输出是 long double 的指数，第二个输出检查它与 `numeric_limits<long double>::min_exponent10` 是否相等。950PR 上预期依次写入 `[-307, 1]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_ldbl_min_10_exp(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<long double>;
    out[0] = LDBL_MIN_10_EXP;
    out[1] = LDBL_MIN_10_EXP == limits::min_exponent10;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
