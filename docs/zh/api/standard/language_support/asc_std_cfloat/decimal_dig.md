# DECIMAL_DIG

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

头文件路径为：`<asc/std/cfloat>`。

`DECIMAL_DIG`给出浮点值往返转换所需的十进制有效位数。

标准语义参考：[cppreference `cfloat`](https://en.cppreference.com/w/cpp/header/cfloat)。

## 声明

直接使用 `DECIMAL_DIG`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。DECIMAL_DIG 是整数常量，给出把最宽浮点类型的值写成十进制再读回时足以保留原值的有效位数。示例比较位数，结果均为 1。预期依次写入 `[1, 1]`。

```cpp
#include <asc/std/cfloat>

extern "C" __global__ __vector__ void example_decimal_dig(__gm__ int* out)
{
    out[0] = DECIMAL_DIG >= DBL_DECIMAL_DIG;
    out[1] = DECIMAL_DIG >= LDBL_DECIMAL_DIG;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
