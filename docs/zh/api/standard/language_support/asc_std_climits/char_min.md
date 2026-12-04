# CHAR_MIN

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

头文件为 `<asc/std/climits>`。

`CHAR_MIN` 给出目标平台 `char` 可表示的最小整数值。普通 char 的范围由目标所选的符号性决定。

## 声明

直接使用 `CHAR_MIN`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

普通 `char` 的范围取决于编译选项。需要固定符号性时，可显式使用 `signed char` 或 `unsigned char`。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。取边界本身与 `numeric_limits<char>::lowest()` 比较，再向区间内部移动一个单位。两次比较均成立，并且不越过下界。950PR 上预期依次写入 `[1, 1]`。

```cpp
#include <asc/std/climits>
#include <asc/std/limits>

extern "C" __global__ __vector__ void example_climits_char_min(__gm__ int* out)
{
    using T = char;
    const T edge = CHAR_MIN;
    out[0] = edge == asc::std::numeric_limits<T>::lowest();
    out[1] = edge + 1 > edge;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
