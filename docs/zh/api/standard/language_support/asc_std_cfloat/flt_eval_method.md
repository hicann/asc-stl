# FLT_EVAL_METHOD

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

`FLT_EVAL_METHOD`说明浮点表达式求值采用的精度方法。

标准语义参考：[cppreference `cfloat`](https://en.cppreference.com/w/cpp/header/cfloat)。

## 声明

直接使用 `FLT_EVAL_METHOD`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

此值描述编译器对中间结果的求值方式，变量声明的类型保持不变。

## 调用示例

`out` 指向全局内存，可写入 1 个 `int`。该整数描述浮点表达式的中间计算精度。0 表示按表达式类型求值，1 表示 float 和 double 至少用 double，2 表示使用 long double，−1 表示无法确定。输出是设备编译器选择的模式。950PR 本次编译配置预期写入 `[0]`。

```cpp
#include <asc/std/cfloat>

extern "C" __global__ __vector__ void example_flt_eval_method(__gm__ int* out)
{
    const int mode = FLT_EVAL_METHOD;
    out[0] = mode;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
