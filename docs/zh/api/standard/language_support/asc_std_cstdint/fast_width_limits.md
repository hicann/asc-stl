# 快速整数范围宏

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

这些宏给出快速整数别名的实际范围。若实现选择比 N 更宽的类型，最大值也能大于精确 N 位整数的最大值。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INT_FAST8_MIN`, `INT_FAST8_MAX`, `UINT_FAST8_MAX`, `INT_FAST16_MIN`, `INT_FAST16_MAX`, `UINT_FAST16_MAX`, `INT_FAST32_MIN`, `INT_FAST32_MAX`, `UINT_FAST32_MAX`, `INT_FAST64_MIN`, `INT_FAST64_MAX`, `UINT_FAST64_MAX`

## 约束说明

每组含有符号最小值、有符号最大值和无符号最大值。无符号类型的最小值为 0，无单独的 UINT…_MIN 宏。

## 调用示例

`out` 指向能容纳 12 个 `int` 的全局内存。输出按 8、16、32、64 位排列。每三项用对应类型的 numeric_limits 核对有符号下界、有符号上界和无符号上界。预期输出 `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_fast_width_limits(__gm__ int* out)
{
    out[0] = INT_FAST8_MIN == s::numeric_limits<s::int_fast8_t>::lowest();
    out[1] = INT_FAST8_MAX == s::numeric_limits<s::int_fast8_t>::max();
    out[2] = UINT_FAST8_MAX == s::numeric_limits<s::uint_fast8_t>::max();
    out[3] = INT_FAST16_MIN == s::numeric_limits<s::int_fast16_t>::lowest();
    out[4] = INT_FAST16_MAX == s::numeric_limits<s::int_fast16_t>::max();
    out[5] = UINT_FAST16_MAX == s::numeric_limits<s::uint_fast16_t>::max();
    out[6] = INT_FAST32_MIN == s::numeric_limits<s::int_fast32_t>::lowest();
    out[7] = INT_FAST32_MAX == s::numeric_limits<s::int_fast32_t>::max();
    out[8] = UINT_FAST32_MAX == s::numeric_limits<s::uint_fast32_t>::max();
    out[9] = INT_FAST64_MIN == s::numeric_limits<s::int_fast64_t>::lowest();
    out[10] = INT_FAST64_MAX == s::numeric_limits<s::int_fast64_t>::max();
    out[11] = UINT_FAST64_MAX == s::numeric_limits<s::uint_fast64_t>::max();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
