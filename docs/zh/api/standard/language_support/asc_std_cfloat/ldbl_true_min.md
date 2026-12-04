# LDBL_TRUE_MIN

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

`LDBL_TRUE_MIN` 给出 `long double` 的最小可表示的正值。该设备格式支持次正规数，因此它比最小正正规值更小。此处使用目标编译器的格式信息，查询该常量无需在设备上执行相应类型的运行时算术。

## 声明

直接使用 `LDBL_TRUE_MIN`，不带括号。在 950PR 上，表达式的类型为 `long double`。

## 约束说明

示例在编译时比较 `long double` 常量，Kernel 将结果写为 `int`。

## 调用示例

用一个 AI Core 执行，out 指向可写两个 int 的全局内存。本次 950PR 设备编译的 long double 采用 binary64。第一个检查在命名空间作用域将宏与该格式的精确十六进制值 `0x1p-1074L` 比较；第二个检查它为正且小于最小正正规值。Kernel 将两个编译期结果依次写回，预期输出 `[1, 1]`。

```cpp
#include <asc/std/cfloat>

constexpr bool ldbl_true_min_exact = LDBL_TRUE_MIN == 0x1p-1074L;
constexpr bool ldbl_true_min_range = LDBL_TRUE_MIN > 0 && LDBL_TRUE_MIN < LDBL_MIN;

extern "C" __global__ __vector__ void example_cfloat_ldbl_true_min(__gm__ int* out)
{
    out[0] = ldbl_true_min_exact;
    out[1] = ldbl_true_min_range;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
