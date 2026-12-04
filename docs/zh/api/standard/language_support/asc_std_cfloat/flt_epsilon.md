# FLT_EPSILON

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

`FLT_EPSILON` 给出 `float` 在 1 处的间距，即 1 与下一个比 1 大的可表示值之间的差。在其他数量级，相邻浮点值的间距可能不同。

## 声明

直接使用 `FLT_EPSILON`，不带括号。在 950PR 上，表达式的类型为 `float`。

## 约束说明

示例在编译时比较 `float` 常量，Kernel 将结果写为 `int`。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。编译时检查常量与 `numeric_limits<float>::epsilon()` 相同，并检查它大于零且小于 1。Kernel 只写入两个整数比较结果。950PR 上预期依次写入 `[1, 1]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_cfloat_flt_epsilon(__gm__ int* out)
{
    using limits = asc::std::numeric_limits<float>;
    constexpr bool matches = FLT_EPSILON == limits::epsilon();
    constexpr bool in_range = FLT_EPSILON > 0 && FLT_EPSILON < 1;
    out[0] = matches;
    out[1] = in_range;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
