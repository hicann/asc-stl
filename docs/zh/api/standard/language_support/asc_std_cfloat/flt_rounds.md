# FLT_ROUNDS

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

`FLT_ROUNDS` 给出浮点加法的舍入方向，类型为 int。0 表示向零，1 表示取最近值，2 表示向正无穷，3 表示向负无穷，−1 表示无法确定。

## 声明

直接使用 `FLT_ROUNDS`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

平台可通过编译器内建操作读取舍入模式；需要这一信息时直接读取宏值，不要求它是编译期常量。

## 调用示例

`out` 指向全局内存，可写入 1 个 `int`。读取目标工具链给出的舍入模式。该环境回读 1，表示取最近值；该宏本身不区分距离相等时的舍入规则。950PR 上预期依次写入 `[1]`。

```cpp
#include <asc/std/cfloat>

extern "C" __global__ __vector__ void example_cfloat_flt_rounds(__gm__ int* out)
{
    const int rounding = FLT_ROUNDS;
    out[0] = rounding;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
