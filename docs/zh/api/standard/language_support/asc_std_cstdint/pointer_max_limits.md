# 指针整数与最大宽度整数范围宏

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

头文件为 `<asc/std/cstdint>`。

INTPTR 与 UINTPTR 宏界定能够保存 void 指针往返转换值的整数类型；INTMAX 与 UINTMAX 宏界定该目标的标准最大宽度整数类型。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INTPTR_MIN`, `INTPTR_MAX`, `UINTPTR_MAX`, `INTMAX_MIN`, `INTMAX_MAX`, `UINTMAX_MAX`

## 约束说明

整数范围不能说明某个整数对应有效地址。只有来自有效指针的合适往返转换用于还原原指针。

## 调用示例

`out` 指向能容纳 6 个 `int` 的全局内存。前三项按顺序比较 intptr_t 的最小值、最大值和 uintptr_t 的最大值。后三项对 intmax_t 和 uintmax_t 做同样检查。预期输出 `[1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_pointer_max_limits(__gm__ int* out)
{
    out[0] = INTPTR_MIN == s::numeric_limits<s::intptr_t>::lowest();
    out[1] = INTPTR_MAX == s::numeric_limits<s::intptr_t>::max();
    out[2] = UINTPTR_MAX == s::numeric_limits<s::uintptr_t>::max();
    out[3] = INTMAX_MIN == s::numeric_limits<s::intmax_t>::lowest();
    out[4] = INTMAX_MAX == s::numeric_limits<s::intmax_t>::max();
    out[5] = UINTMAX_MAX == s::numeric_limits<s::uintmax_t>::max();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
