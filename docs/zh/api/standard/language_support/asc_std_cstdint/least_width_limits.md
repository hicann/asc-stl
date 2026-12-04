# 最小宽度整数范围宏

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

这些宏给出最小宽度整数别名的实际范围。N 是要求的最低位宽，具体上、下界取决于目标选择的类型。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INT_LEAST8_MIN`, `INT_LEAST8_MAX`, `UINT_LEAST8_MAX`, `INT_LEAST16_MIN`, `INT_LEAST16_MAX`, `UINT_LEAST16_MAX`, `INT_LEAST32_MIN`, `INT_LEAST32_MAX`, `UINT_LEAST32_MAX`, `INT_LEAST64_MIN`, `INT_LEAST64_MAX`, `UINT_LEAST64_MAX`

## 约束说明

每组含有符号最小值、有符号最大值和无符号最大值。无符号类型的最小值为 0，无单独的 UINT…_MIN 宏。

## 调用示例

`out` 指向能容纳 12 个 `int` 的全局内存。输出按 8、16、32、64 位排列。每三项用对应类型的 numeric_limits 核对有符号下界、有符号上界和无符号上界。预期输出 `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_least_width_limits(__gm__ int* out)
{
    out[0] = INT_LEAST8_MIN == s::numeric_limits<s::int_least8_t>::lowest();
    out[1] = INT_LEAST8_MAX == s::numeric_limits<s::int_least8_t>::max();
    out[2] = UINT_LEAST8_MAX == s::numeric_limits<s::uint_least8_t>::max();
    out[3] = INT_LEAST16_MIN == s::numeric_limits<s::int_least16_t>::lowest();
    out[4] = INT_LEAST16_MAX == s::numeric_limits<s::int_least16_t>::max();
    out[5] = UINT_LEAST16_MAX == s::numeric_limits<s::uint_least16_t>::max();
    out[6] = INT_LEAST32_MIN == s::numeric_limits<s::int_least32_t>::lowest();
    out[7] = INT_LEAST32_MAX == s::numeric_limits<s::int_least32_t>::max();
    out[8] = UINT_LEAST32_MAX == s::numeric_limits<s::uint_least32_t>::max();
    out[9] = INT_LEAST64_MIN == s::numeric_limits<s::int_least64_t>::lowest();
    out[10] = INT_LEAST64_MAX == s::numeric_limits<s::int_least64_t>::max();
    out[11] = UINT_LEAST64_MAX == s::numeric_limits<s::uint_least64_t>::max();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
