# 精确宽度整数范围宏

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

N 指 8、16、32 或 64。宏给出精确 N 位整数类型的可表示范围。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INT8_MIN`, `INT8_MAX`, `UINT8_MAX`, `INT16_MIN`, `INT16_MAX`, `UINT16_MAX`, `INT32_MIN`, `INT32_MAX`, `UINT32_MAX`, `INT64_MIN`, `INT64_MAX`, `UINT64_MAX`

## 约束说明

每组含有符号最小值、有符号最大值和无符号最大值。无符号类型的最小值为 0，无单独的 UINT…_MIN 宏。

## 调用示例

`out` 指向能容纳 12 个 `int` 的全局内存。输出按 8、16、32、64 位排列。每三项用对应类型的 numeric_limits 核对有符号下界、有符号上界和无符号上界。预期输出 `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_exact_width_limits(__gm__ int* out)
{
    out[0] = INT8_MIN == s::numeric_limits<s::int8_t>::lowest();
    out[1] = INT8_MAX == s::numeric_limits<s::int8_t>::max();
    out[2] = UINT8_MAX == s::numeric_limits<s::uint8_t>::max();
    out[3] = INT16_MIN == s::numeric_limits<s::int16_t>::lowest();
    out[4] = INT16_MAX == s::numeric_limits<s::int16_t>::max();
    out[5] = UINT16_MAX == s::numeric_limits<s::uint16_t>::max();
    out[6] = INT32_MIN == s::numeric_limits<s::int32_t>::lowest();
    out[7] = INT32_MAX == s::numeric_limits<s::int32_t>::max();
    out[8] = UINT32_MAX == s::numeric_limits<s::uint32_t>::max();
    out[9] = INT64_MIN == s::numeric_limits<s::int64_t>::lowest();
    out[10] = INT64_MAX == s::numeric_limits<s::int64_t>::max();
    out[11] = UINT64_MAX == s::numeric_limits<s::uint64_t>::max();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
