# LDBL_EPSILON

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

`LDBL_EPSILON` 给出 `long double` 在 1 处的间距，即 1 与下一个比 1 大的可表示值之间的差。在其他数量级，相邻浮点值的间距可能不同。此处使用目标编译器的格式信息，查询该常量无需在设备上执行相应类型的运行时算术。

## 声明

直接使用 `LDBL_EPSILON`，不带括号。在 950PR 上，表达式的类型为 `long double`。

## 约束说明

示例在编译时比较 `long double` 常量，Kernel 将结果写为 `int`。

## 调用示例

用一个 AI Core 执行，out 指向可写两个 int 的全局内存。本次 950PR 设备编译的 long double 采用 binary64。第一个检查在命名空间作用域将宏与该格式的精确十六进制值 `0x1p-52L` 比较；第二个检查它大于 0 且小于 1。Kernel 将两个编译期结果依次写回，预期输出 `[1, 1]`。

```cpp
#include <asc/std/cfloat>

constexpr bool ldbl_epsilon_exact = LDBL_EPSILON == 0x1p-52L;
constexpr bool ldbl_epsilon_range = LDBL_EPSILON > 0 && LDBL_EPSILON < 1;

extern "C" __global__ __vector__ void example_cfloat_ldbl_epsilon(__gm__ int* out)
{
    out[0] = ldbl_epsilon_exact;
    out[1] = ldbl_epsilon_range;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
